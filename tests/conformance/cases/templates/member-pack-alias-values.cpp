/* cf-test
purpose = "Expand both value packs in the target of a member alias."
clauses = ["temp.variadic", "temp.mem"]
mode = "run"
result = 42
*/
template<int... I> struct Y {
  static constexpr int value = (I + ... + 0);
};
template<int... I> struct X {
  template<int... J> using type = Y<(I + J)...>;
};
int main() { return X<11, 22>::type<3, 6>::value; }
