#include <cctype>
#include <iostream>
#include <string>

bool match(const std::string &input_line, const std::string &pattern,
           int index1, int index2) {
  int i = index1, last = input_line.size(), pbegin = index2,
      pend = pattern.length();
  if (i == 0 && pattern[0] == '^') {
    pbegin = 1;
    last = 1;
  }
  if (pattern[pattern.size() - 1] == '$') {
    --pend;
  }
  while (i < last) {
    int j = pbegin, x = i++;
    while (j < pattern.size() && x < input_line.size()) {
      if (pattern[j] == '\\') {
        ++j;
        if (pattern[j] == 'd') {
          if (isdigit(input_line[x]))
            ++x;
          else {
            if (j < pattern.size() - 1 && pattern[j + 1] == '?') {
              ++j;
            } else {
              break;
            }
          }
        } else if (pattern[j] == 'w') {
          if (isalnum(input_line[x]))
            ++x;
          else {
            if (j < pattern.size() - 1 && pattern[j + 1] == '?') {
              ++j;
            } else {
              break;
            }
          }
        } else {
          throw std::runtime_error("Unhandled pattern " + pattern);
        }
        if (j < pattern.size() - 1 &&
            (pattern[j + 1] == '+' || pattern[j + 1] == '?')) {
          if (match(input_line, pattern, x, j - 1)) {
            return true;
          } else {
            ++j;
          }
        }
      } else if (pattern[j] == '[') {
        int end = pattern.find(']', j);
        if (end == -1) {
          throw std::runtime_error("No closing square bracket found in " +
                                   pattern);
        }
        ++j;
        if (pattern[j] == '^') {
          if (pattern.substr(j + 1, end - j - 1).find(input_line[x]) !=
              std::string::npos) {
            if (end < pattern.size() - 1 && pattern[end + 1] == '?') {
              if (match(input_line, pattern, x, end + 2))
                return true;
            } else {
              break;
            }
          }
        } else {
          if (pattern.substr(j, end - j).find(input_line[x]) ==
              std::string::npos) {
            if (end < pattern.size() - 1 && pattern[end + 1] == '?') {
              if (match(input_line, pattern, x, end + 2))
                return true;
            } else {
              break;
            }
          }
        }
        ++x;
        if (end < pattern.size() - 1 &&
            (pattern[end + 1] == '+' || pattern[end + 1] == '?')) {
          if (match(input_line, pattern, x, j - 1))
            return true;
        }
        j = end + 1;
      } else if (pattern[j] == '.') {
        ++x;
      } else if (pattern[j] == '(') {
        int firstBreak = pattern.find('|', j);
        int secondBreak = pattern.find('|', firstBreak + 1);
        while (secondBreak != -1) {
          if (match(input_line, pattern, x, firstBreak + 1)) {
            return true;
          }
          firstBreak = secondBreak;
          secondBreak = pattern.find('|', firstBreak + 1);
        }
        if (match(input_line, pattern, x, firstBreak + 1)) {
          return true;
        }
      } else if (pattern[j] == '|') {
        j = pattern.find(')', j);
      } else if (pattern[j] == ')') {
        ++j;
        continue;
      } else {
        if (pattern[j] == '+' || pattern[j] == '?') {
          if (match(input_line, pattern, x, j - 1)) {
            return true;
          }
          ++j;
        }
        if (pattern[j] != input_line[x]) {
          if (j < pattern.size() - 1 && pattern[j + 1] == '?') {
            ++j;
          } else {
            break;
          }
        } else {
          ++x;
        }
      }
      ++j;
    }
    if (x == input_line.length()) {
      if (j == pend - 1 && pattern[j] == ')')
        return true;
      if (pattern[j] == '|' && pattern.find(')', j) == pend-1)
        return true;
    }
    if (j == pend) {
      if (pend == pattern.size())
        return true;
      else {
        return x == input_line.length();
      }
    }
  }
  return false;
}

bool match_pattern(const std::string &input_line, const std::string &pattern) {
  if (pattern.length() == 1) {
    return input_line.find(pattern) != std::string::npos;
  } else if (pattern == "\\d") {
    return input_line.find_first_of("1234567890") != std::string::npos;
  } else if (pattern == "\\w") {
    for (char c : input_line) {
      if (isalnum(c))
        return true;
    }
    return false;
  } else if (pattern[0] == '[' && pattern[pattern.size() - 1] == ']') {
    if (pattern[1] == '^')
      return input_line.find_first_of(pattern.substr(2, pattern.size() - 3)) ==
             std::string::npos;
    return input_line.find_first_of(pattern.substr(1, pattern.size() - 2)) !=
           std::string::npos;
  } else if (pattern.length() > 1) {
    return match(input_line, pattern, 0, 0);
  } else {
    throw std::runtime_error("Unhandled pattern " + pattern);
  }
}

int main(int argc, char *argv[]) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  if (argc != 3) {
    std::cerr << "Expected two arguments" << std::endl;
    return 1;
  }

  std::string flag = argv[1];
  std::string pattern = argv[2];

  if (flag != "-E") {
    std::cerr << "Expected first argument to be '-E'" << std::endl;
    return 1;
  }

  std::string input_line;
  std::getline(std::cin, input_line);

  try {
    if (match_pattern(input_line, pattern)) {
      std::cout << "matched\n";
      return 0;
    } else {
      std::cout << "not matched\n";
      return 1;
    }
  } catch (const std::runtime_error &e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
}
