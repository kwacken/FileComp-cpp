#ifndef FCOMP_HPP
#define FCOMP_HPP

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <array>

#include "diff.hpp"

#define MAXLINES 1000
#define ORIGIN MAXLINES

using namespace std;

vector<string> load_file(ifstream&);
void diff(ifstream&, ifstream&);


#endif
