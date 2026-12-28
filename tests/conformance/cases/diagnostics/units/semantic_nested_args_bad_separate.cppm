export module semantic_nested_args_bad_separate;
export template<class... U> struct List {};
export template<class X> struct Box {
  X data;
};
export template<class... T> int f(List<T...>, Box<T>... p) {
  return 36 + (sizeof(p.data) + ... + 0);
}
