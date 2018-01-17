#include "fcomp.hpp"

int main(int argc, char* argv[]) {
  ifstream file1;
  ifstream file2;

  if(argc != 3)
    exit(1);


  file1.open(argv[1], ios::in);
  file2.open(argv[2], ios::in);

  diff(file1, file2);

  file1.close();
  file2.close();
  return 0;
}


// Take a filestream and load its contents, by line, into a vector
vector<string> load_file(ifstream &file) {
  string tmp;
  vector<string> to_ret;

  while(!(file.eof())) {
    getline(file, tmp);

    to_ret.push_back(tmp);
  }

  return to_ret;
}

void diff(ifstream &file1, ifstream &file2) {
  int max_d, m, n, lower, upper, d, k, row, col;

  max_d = 2*MAXLINES;

  array<int, 2*MAXLINES+1> last_d;
  array<vector<Edit>, 2*MAXLINES+1> script;

  vector<string> A = load_file(file1);
  vector<string> B = load_file(file2);

  m = A.size();
  n = B.size();

  for(row = 0; row < m && row < n && A[row] == B[row]; ++row)
    ;

  last_d[ORIGIN] = row;
  script[ORIGIN] = {};
  lower = (row == m) ? ORIGIN + 1 : ORIGIN - 1;
  upper = (row == n) ? ORIGIN - 1 : ORIGIN + 1;

  if(lower > upper) {
    cout << "These files are identical" << endl;
    exit(0);
  }

  for(d = 1; d <= max_d; ++d) {
    for(k = lower; k <= upper; k += 2) {
      vector<Edit> old_list;
      Edit new_edit = Edit();

      if(k == ORIGIN-d || k != ORIGIN+d && last_d[k+1] >= last_d[k-1]) {
        row = last_d[k+1]+1;
        old_list = script[k+1];
        new_edit.set_op(DELETE);
      }
      else {
        row = last_d[k-1];
        old_list = script[k-1];
        new_edit.set_op(INSERT);
      }

      new_edit.set_line1(row);
      new_edit.set_line2(col = row + k - ORIGIN);
      old_list.push_back(new_edit);
      script[k] = old_list;

      while(row < n && col < n && A[row] == B[col]) {
        ++row;
        ++col;
      }
      last_d[k] = row;

      if(row == m && col == n) {
        cout << script[k][1] << endl;
        exit(0);
      }

      if(row == m)
        lower = k + 2;

      if(col == n)
        upper = k - 2;
    }

    --lower;
    ++upper;
  }

}

