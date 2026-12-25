/* cf-test
purpose = "Project nontrivial pack expansions (Ts*... and Box<Ts>...) in C++20/23/26 alias class template argument deduction."
clauses = ["over.match.class.deduct", "temp.alias"]
mode = "run"
result = 42
*/
template <class T> struct Box {
  T value;
};
template <class... Ts> struct Pack {
  int count;
  constexpr Pack(Ts...) : count(int(sizeof...(Ts))) {}
};
template <class... Ts> Pack(Ts...) -> Pack<Ts...>;

template <class... Ts> using PtrPack = Pack<Ts *...>;
template <class... Ts> using BoxPack = Pack<Box<Ts>...>;

int main() {
  int a = 1, b = 2;
  PtrPack pp(&a, &b);
  BoxPack bp(Box<int>{10}, Box<double>{2.0}, Box<char>{'x'});
  return pp.count * 10 + bp.count * 7 + 1;
}
