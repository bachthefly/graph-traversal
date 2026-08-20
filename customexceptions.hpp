//========================================================
// customexceptions.hpp
// DATE: December 4th
// AUTHORS: Max Bonsteel, Liam Kaznelson, Bach Nguyen
// DESCRIPTION: Provides names and definitions for the
// exceptions in the customexceptions class.
//========================================================

#ifndef CUSTOMEXCEPTIONS_HPP
#define CUSTOMEXCEPTIONS_HPP

#include <iostream>
#include <exception>
using namespace std;

class edge_exception : public std::exception { 
public:
    const char* what() const noexcept override { 
        return "Error: Edge not found.";
    }
};

class range_exception : public std::exception { 
public:
    const char* what() const noexcept override { 
        return "Vertex out of range.";
    }
};
class read_exception : public std::exception { 
public:
    const char* what() const noexcept override { 
        return "Input reading error.";
    }
};

#endif 