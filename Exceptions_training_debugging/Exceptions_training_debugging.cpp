/***************************
 * Автор:    Рычков Михаил *
 * Название: Исключения    *
 * Вариант:  24            *
 ***************************/

#include <iostream>
#include <fstream>
#include <stdexcept>
#include <string>

using namespace std;

constexpr int minSideLength = 1;
constexpr int maxSideLength = 1000;
constexpr int perimeterMultiplier = 2;

int parseInteger(const string& text, int lineNumber) {
  size_t used = 0;
  int value = 0;

  try {
    value = stoi(text, &used);
  } catch (const invalid_argument&) {
    throw invalid_argument("Строка " + to_string(lineNumber) + ": неверная запись числа");
  } catch (const out_of_range&) {
    throw out_of_range("Строка " + to_string(lineNumber) + ": число слишком большое");
  }

  if (used != text.size()) {
    throw invalid_argument("Строка " + to_string(lineNumber) + ": лишние символы после числа");
  }

  return value;
}

void calculateRectangle(int firstSide, int secondSide, int& area, int& perimeter) {
  if (firstSide < minSideLength || firstSide > maxSideLength) {
    throw out_of_range("Первая сторона должна быть от 1 до 1000 см");
  }

  if (secondSide < minSideLength || secondSide > maxSideLength) {
    throw out_of_range("Вторая сторона должна быть от 1 до 1000 см");
  }

  area = firstSide * secondSide;
  perimeter = perimeterMultiplier * (firstSide + secondSide);
}

int main() {
  try {
    string fileName = "input.txt";
    string firstLine;
    string secondLine;
    string extraLine;
    int firstSide = 0;
    int secondSide = 0;
    int area = 0;
    int perimeter = 0;

    ifstream inputFile(fileName);

    if (!inputFile.is_open()) {
      throw runtime_error("Не удалось открыть файл" + fileName);
    }

    if (!getline(inputFile, firstLine)) {
      if (inputFile.bad()) {
        throw runtime_error("Ошибка чтения файла");
      }

      throw invalid_argument("В файле отсутствует первая строка");
    }

    if (!getline(inputFile, secondLine)) {
      if (inputFile.bad()) {
        throw runtime_error("Ошибка чтения файла");
      }

      throw invalid_argument("В файле отсутствует вторая строка");
    }

    if (getline(inputFile, extraLine)) {
      throw invalid_argument("В файле должно быть ровно две строки");
    }

    if (inputFile.bad()) {
      throw runtime_error("Ошибка чтения файла");
    }

    firstSide = parseInteger(firstLine, 1);
    secondSide = parseInteger(secondLine, 2);

    calculateRectangle(firstSide, secondSide, area, perimeter);

    cout << "Площадь: " << area << " см^2\n";
    cout << "Периметр: " << perimeter << " см\n";

  } catch (const invalid_argument& error) {
    cerr << "Ошибка формата: " << error.what() << '\n';
    return 1;
  } catch (const out_of_range& error) {
    cerr << "Недопустимое значение: " << error.what() << '\n';
    return 1;
  } catch (const exception& error) {
    cerr << "Ошибка выполнения: " << error.what() << '\n';
    return 1;
  }

  return 0;
}