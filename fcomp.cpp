#include "fcomp.hpp"

#include <fstream>
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
  if(argc != 3) {
    cerr << "usage: " << argv[0] << " FILE1 FILE2" << endl;
    return 2;
  }

  vector<string> A, B;
  if(!load_file(argv[1], A)) {
    cerr << "Could not read file: " << argv[1] << endl;
    return 2;
  }
  if(!load_file(argv[2], B)) {
    cerr << "Could not read file: " << argv[2] << endl;
    return 2;
  }

  Diff script;
  if(!diff(A, B, script)) {
    cerr << "Files differ by more than " << MAX_CHANGES << " edits" << endl;
    return 2;
  }

  if(script.empty()) {
    cout << "These files are identical" << endl;
    return 0;
  }

  for(const Edit& e : script)
    cout << e << endl;

  return 1;
}

// Take a filestream and load its contents, by line, into a vector
bool load_file(const string& path, vector<string>& lines) {
  ifstream file(path);
  if(!file)
    return false;

  string tmp;
  while(getline(file, tmp)) {
    if(!tmp.empty() && tmp.back() == '\r')
      tmp.pop_back();
    lines.push_back(tmp);
  }

  return !file.bad();
}

bool diff(const vector<string>& A, const vector<string>& B, Diff& result) {
  int m = A.size();
  int n = B.size();
  int row, col;

  vector<int> last_d(2*MAX_CHANGES + 1);
  vector<Diff> script(2*MAX_CHANGES + 1);

  for(row = 0; row < m && row < n && A[row] == B[row]; ++row)
    ;

  last_d[ORIGIN] = row;
  int lower = (row == m) ? ORIGIN + 1 : ORIGIN - 1;
  int upper = (row == n) ? ORIGIN - 1 : ORIGIN + 1;

  if(lower > upper) {
    result.clear();
    return true;
  }

  for(int d = 1; d <= MAX_CHANGES; ++d) {
    for(int k = lower; k <= upper; k += 2) {
      Edit new_edit;

      if(k == ORIGIN-d || (k != ORIGIN+d && last_d[k+1] >= last_d[k-1])) {
        row = last_d[k+1] + 1;
        script[k] = script[k+1];
        new_edit = Edit(DELETE, row);
      }
      else {
        row = last_d[k-1];
        script[k] = script[k-1];
        new_edit = Edit(INSERT, row, row + k - ORIGIN);
      }
      script[k].push_back(new_edit);

      col = row + k - ORIGIN;
      while(row < m && col < n && A[row] == B[col]) {
        ++row;
        ++col;
      }
      last_d[k] = row;

      if(row == m && col == n) {
        result = script[k];
        return true;
      }

      if(row == m)
        lower = k + 2;

      if(col == n)
        upper = k - 2;
    }

    --lower;
    ++upper;
  }

  return false;
}
