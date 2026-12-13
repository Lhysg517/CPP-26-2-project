#ifndef CSVLOADER_H
#define CSVLOADER_H

#include <string>

class StockData;

// [클래스]
class CSVLoader
{
public:
    // [정적 멤버 함수, 참조자, bool 반환형]
    static bool loadPrices(const std::string& filePath, StockData& stock);
};

#endif