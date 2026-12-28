/* cf-test
purpose = "Match distinct constant packs in the same parameter type."
clauses = ["temp.variadic", "temp.mem", "temp.deduct.call"]
mode = "run"
result = 42
*/
template<int I, int J> struct Type {};
template<int... I> struct S {
  template<int... J> int f(Type<I, J>...) { return (J + ... + 0); }
};
int main() { return S<1, 2>{}.f(Type<1, 13>{}, Type<2, 29>{}); }
