export module semantic_call_pack_inside;
template<class... V> struct Box {
  int value;
};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<Box<U...>>();
}
