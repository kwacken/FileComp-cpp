#include "diff.hpp"

std::ostream& operator<<(std::ostream& os, const Edit& obj) {
  if(obj.op == INSERT)
    os << "Insert line " << obj.line2 << " at " << obj.line1;
  else
    os << "Delete line " << obj.line1;

  return os;
}
