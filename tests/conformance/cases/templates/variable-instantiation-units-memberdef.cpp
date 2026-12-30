/* cf-test
purpose = "Link an explicit instantiation of a static member variable template."
clauses = ["temp.explicit", "temp.inst", "basic.link"]
units = ["units/variable-instantiation-units-memberdef.cc"]
mode = "run"
result = 42
*/
struct X {
  template<class T> static T v;
};
extern template int X::v<int>;
int main() { return X::v<int>; }
