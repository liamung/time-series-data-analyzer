#include "TimeSeries.h"
#include <iostream>

// Constructor
TimeSeries::TimeSeries(const std::string& countryName, const std::string& countryCode, const std::string& seriesName, const std::string& seriesCode) 
    : countryName(countryName), countryCode(countryCode), seriesName(seriesName), seriesCode(seriesCode), size(0), cap(2) {
    years = new int[cap]; // Initialize arrays of size 2
    data = new double[cap];
}

// Destructor
TimeSeries::~TimeSeries() { // Delete arrays
    //std::cout<<"deleting time series"<<std::endl;
    delete[] years;
    delete[] data;
    //std::cout<<"Time Series Deleted"<<std::endl;
}

// Private method to resize arrays
void TimeSeries::resize() {
    if (size == cap) { // Double the size of the arrays if they are full
        cap = 2 * cap;
    } else if (size == cap / 4 && cap > 2) { // Halve the size of the arrays if they are less than 1/4 full
        cap = cap / 2;
    } else {
        return;
    }

    int *newYears = new int[cap]; // Create new arrays with the new size
    double *newData = new double[cap]; 

    for (int i{}; i < size; i++) { // Copy the data from the old arrays to the new arrays
        newYears[i] = years[i];
        newData[i] = data[i];
    }

    delete[] years; // Delete the old arrays
    delete[] data;
    years = newYears; // Point the old array pointers to the new arrays
    data = newData;
}

// Other methods
void TimeSeries::addData(int i, int year, double value) { // Add data to the arrays at index i and checks if the arrays need to be resized
    resize();
    years[i] = year;
    data[i] = value;
    size++;
}

int TimeSeries::getYear(int i) { // Return the year at index i
    return years[i];
}

void TimeSeries::setYear(int i, int newYear) { // Set the year at index i to newYear
    years[i] = newYear;
}

double TimeSeries::getData(int i) { // Return the data at index i
    return data[i];
}

void TimeSeries::setData(int i, double newData) { // Set the data at index i to newData
    data[i] = newData;
}

int TimeSeries::getSize() { // Return the size of the arrays
    return size;
}

std::string TimeSeries::getCountryName() { // Return the series code
    return countryName;
}

std::string TimeSeries::getCountryCode() { // Return the series code
    return countryCode;
}

std::string TimeSeries::getSeriesName() { // Return the series code
    return seriesName;
}

std::string TimeSeries::getSeriesCode() { // Return the series code
    return seriesCode;
}

void TimeSeries::shiftLeft(int target, int year, double value) { // Shift the arrays to the left starting at index target
    for (int i = target; i < size - 1; i++) { // Shift the data to the left starting at index target
        years[i] = years[i + 1];
        data[i] = data[i + 1];
    }
    size--;
    resize();
}

void TimeSeries::shift(int target, int year, double value) { // Shift the arrays to the right starting at index target and insert year and value at index target
    resize();
    size++;
    for (int i = size - 1; i > target; i--) { // Shift the data to the right starting at index target
        years[i] = years[i - 1];
        data[i] = data[i - 1];
    }
    years[target] = year; // Insert year and value at index target
    data[target] = value;
}

void TimeSeries::check(int i) { // Print the year, data, size, and capacity of the arrays at index i, used for debugging
    std::cout << years[i] << ": " << data[i] << " | Size = " << size << " | Cap = " << cap << std::endl;
}

double TimeSeries::mean() { // Calculate the mean of the data in the arrays
    double sum{};
    if(size == 0) { // Return -1.0 if the size is 0
        return -1.0;
    }
    for (int i{}; i < size; i++) { // Sum the data in the arrays
        sum += data[i];
    }
    return sum / size; // Return the mean
}

TimeSeries * TimeSeries::copy() { // Create a new TimeSeries object with the same data as the current TimeSeries object
    TimeSeries * newTS = new TimeSeries(countryName, countryCode, seriesName, seriesCode); // Create a new TimeSeries object
    for (int i{}; i < size; i++) { // Copy the data from the current TimeSeries object to the new TimeSeries object
        newTS->addData(i, years[i], data[i]);
    }
    return newTS; // Return the new TimeSeries object
}