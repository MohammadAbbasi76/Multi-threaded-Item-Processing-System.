#include "inputFile.h"
#include "inputNumber.h"

bool isNumber(const std::string &input) {
  for (char ch : input) {
    if (!std::isdigit(ch)) {
      return false;
    }
  }
  return true;
}

bool isValidFilePath(const std::string &input) {
  std::ifstream file(input);
  return file.good();
}

int main() {

  std::string input;
  std::cout << "Enter a string (either a number or a file path): ";
  std::getline(std::cin, input);

  if (isNumber(input)) {
    int num = std::stoi(input);
    ApplicationPartOne appPartOne(1000, 100000, 1000);
    appPartOne.run(num);

    
  } else if (isValidFilePath(input)) {

    FileProcessorApplicationPartTwo appPartTwo;
    appPartTwo.run(input);

  } else {
    std::cout << "The input is neither a valid number nor a valid file path."
              << std::endl;
  }
  return 0;
}
