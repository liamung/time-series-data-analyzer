#ifndef TIMESERIES_H
#define TIMESERIES_H
#include <iostream>
/*
  CITATION:
  
  Use of ChatGPT for format of this header file. I was a little unsure of the proper etiquette to format header files so I asked ChatGPT: "How should I structure a header file in cpp for a class."

*/
class TimeSeries {
private:
    std::string countryName;
    std::string countryCode;
    std::string seriesName;
    std::string seriesCode;
    int *years;
    double *data;
    int size;
    int cap;

    void resize();

public:
    TimeSeries(const std::string& countryName, const std::string& countryCode, const std::string& seriesName, const std::string& seriesCode);
    ~TimeSeries();

    void addData(int i, int year, double value);
    int getYear(int i);
    void setYear(int i, int newYear);
    double getData(int i);
    void setData(int i, double newData);
    int getSize();
    std::string getCountryName();
    std::string getCountryCode();
    std::string getSeriesName();
    std::string getSeriesCode();
    void shiftLeft(int target, int year, double value);
    void shift(int target, int year, double value);
    void check(int i);
    double mean();
    TimeSeries * copy();
};

#endif // TIMESERIES_H
