/* cf-test
purpose = "Valid reference returns remain accepted in C++26."
clauses = ["stmt.return"]
years = [20, 23, 26]
mode = "run"
result = 42
*/
struct S {
  int x;
};
struct Ref {
  int &r;
};
struct Conv {
  int *p;
  operator int &() const { return *p; }
};
const int &id(const int &x) { return x; }
const int &lval(const int &x) { return x; }
int &&xval(int &x) { return static_cast<int &&>(x); }
int &&member_xval(S &s) { return static_cast<S &&>(s).x; }
int &ref_member(int &x) { return Ref{x}.r; }
const int &call_ref(int &x) { return id(x); }
const int &call_ref_temp() { return id(42); }
const int &comma_lval(int &x) { return (42, x); }
const int &braced_lval(int &x) { return {x}; }
int &conv_lval(int &x) { return Conv{&x}; }

int main() {
  int a = 42;
  S s{42};
  int ok = (lval(a) == 42) && (xval(a) == 42) && (member_xval(s) == 42) &&
           (ref_member(a) == 42) && (call_ref(a) == 42) &&
           (comma_lval(a) == 42) && (braced_lval(a) == 42) &&
           (conv_lval(a) == 42);
  return ok ? 42 : 1;
}
