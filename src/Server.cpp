#include <cctype>
#include <iostream>
#include <string>

bool match(const std::string &input_line, const std::string &pattern) {
  int i{0}, last = input_line.size(), pbegin{0}, pend=pattern.length();
  if (pattern[0] == '^') {
    pbegin = 1;
    last = 1;
  }
  if (pattern[pattern.size()-1] == '$') {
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
          else
            break;
        } else if (pattern[j] == 'w') {
          if (isalnum(input_line[x]))
            ++x;
          else
            break;
        } else {
          throw std::runtime_error("Unhandled pattern " + pattern);
        }
      } else if (pattern[j] == '[') {
        int end = pattern.find(']', j);
        if (end == -1) {
          throw std::runtime_error("No closing square bracket found in " +
                                   pattern);
        }
        ++j;
        if (pattern[j] == '^') {
          if (input_line.find_first_of(pattern.substr(j + 1, end - j - 1)) !=
              std::string::npos) {
            return false;
          } else
            j = end;
        } else {
          if (input_line.find_first_of(pattern.substr(j, end - j)) ==
              std::string::npos) {
            return false;
          } else
            j = end;
        }
      } else {
        if (pattern[j] != input_line[x]) {
          break;
        }
        else {
          ++x;
        }
      }
      ++j;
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
    return match(input_line, pattern);
  } else {
    throw std::runtime_error("Unhandled pattern " + pattern);
  }
}

int main(int argc, char *argv[]) {
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;

  // You can use print statements as follows for debugging, they'll be visible
  // when running tests.
  std::cout << "Logs from your program will appear here" << std::endl;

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

  // Uncomment this block to pass the first stage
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
