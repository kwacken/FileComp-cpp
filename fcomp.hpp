#ifndef FCOMP_HPP
#define FCOMP_HPP

#include <string>
#include <vector>

#include "diff.hpp"

#define MAX_CHANGES 1000
#define ORIGIN MAX_CHANGES

bool load_file(const std::string& path, std::vector<std::string>& lines);
bool diff(const std::vector<std::string>& A, const std::vector<std::string>& B,
          Diff& result);

#endif
