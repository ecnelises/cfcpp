/* cf-test
purpose = "Scan integers and hexadecimal reals and count consumed wide characters."
clauses = ["cwchar.syn", "c.files"]
mode = "run"
result = 42
hosted = true
*/
#include <cwchar>
int main() {
  int a, b, n;
  long long l;
  double x;
  int k = std::swscanf(L"12 0x2a -4294967296 0x1.8p-1!", L"%d %i %lld %lf%n",
                       &a, &b, &l, &x, &n);
  if (k != 4)
    return 1;
  if (a != 12 || b != 42 || l != -4294967296LL || x != 0.75)
    return 2;
  return n == int(std::wcslen(L"12 0x2a -4294967296 0x1.8p-1")) ? b : 3;
}
