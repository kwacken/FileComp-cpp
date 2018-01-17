#include "diff.hpp"

ostream& operator<<(ostream& os, const Edit& obj) {
  if(obj.op == INSERT) {
    os << "Insert ";
    os << obj.line1 << ":" << obj.line2;
  }
  else {
    os << "Delete ";
    os << obj.line1;
  }

  return os;
}
