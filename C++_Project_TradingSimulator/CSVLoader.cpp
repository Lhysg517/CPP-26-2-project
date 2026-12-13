#include "CSVLoader.h"
#include "StockData.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <stdexcept>

// [함수, 문자열, 반복문]
static std::string trim(const std::string& input)
{
    std::size_t begin = 0;
    std::size_t end = input.size();

    while (begin < end &&
           std::isspace(static_cast<unsigned char>(input[begin])))
        begin++;

    while (end > begin &&
           std::isspace(static_cast<unsigned char>(input[end - 1])))
        end--;

    return input.substr(begin, end - begin);
}

// [정적 멤버 함수, 파일 입출력, 참조자, bool 반환형]
bool CSVLoader::loadPrices(const std::string& filePath, StockData& stock)
{
    // [ifstream, 조건문]
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cout << "CSV Error: Cannot open "
                  << filePath << std::endl;
        return false;
    }

    // [STL vector, 지역 변수]
    std::vector<double> loadedPrices;
    std::string line;
    int lineNumber = 0;

    // [while 반복문, getline]
    while (std::getline(file, line))
    {
        lineNumber++;
        std::string value = trim(line);

        // [조건문]
        if (lineNumber == 1 &&
            (value == "price" || value == "Price"))
            continue;

        if (value.empty())
        {
            std::cout << "CSV Error: Empty value at line "
                      << lineNumber << std::endl;
            return false;
        }

        // [문자열 변환, 예외 처리]
        double price = 0;
        std::size_t parsedLength = 0;

        try
        {
            price = std::stod(value, &parsedLength);
        }
        catch (const std::exception&)
        {
            std::cout << "CSV Error: Invalid number at line "
                      << lineNumber << std::endl;
            return false;
        }

        // [조건문, 논리 연산자]
        if (parsedLength != value.size() ||
            !std::isfinite(price) || price <= 0)
        {
            std::cout << "CSV Error: Invalid price at line "
                      << lineNumber << std::endl;
            return false;
        }

        // [조건문, 배열 크기 검사]
        if (stock.getPriceCount() +
            static_cast<int>(loadedPrices.size()) >= 30)
        {
            std::cout << "CSV Error: StockData supports up to 30 prices"
                      << std::endl;
            return false;
        }

        // [STL vector, 멤버 함수]
        loadedPrices.push_back(price);
    }

    if (loadedPrices.empty())
    {
        std::cout << "CSV Error: No price data" << std::endl;
        return false;
    }

    // [범위 기반 for 반복문, 멤버 함수 호출]
    for (double price : loadedPrices)
        stock.addPrice(price);

    std::cout << "CSV Load Success: "
              << loadedPrices.size() << " prices"
              << std::endl;

    return true;
}