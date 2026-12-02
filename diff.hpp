#ifndef DIFF_HPP
#define DIFF_HPP

#include <iostream>
#include <vector>

enum edit_ops { INSERT, DELETE };

class Edit {
 public:
  Edit(edit_ops new_op = INSERT, int first_line = 0, int second_line = 0)
    : op(new_op), line1(first_line), line2(second_line) {}
  friend std::ostream& operator<<(std::ostream& os, const Edit& obj);

  void set_op(edit_ops new_op) { op = new_op; }
  void set_line1(int new_line) { line1 = new_line; }
  void set_line2(int new_line) { line2 = new_line; }

 private:
  edit_ops op;
  int line1;
  int line2;
};

typedef std::vector<Edit> Diff;

#endif
