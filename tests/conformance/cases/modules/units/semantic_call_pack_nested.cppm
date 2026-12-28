export module semantic_call_pack_nested;
template<class V> struct Box {
  V value;
};
template<class V> struct View {
  V data;
};
export template<class T, class... U> int eval(T &x, U... u) {
  return x.template run<View<Box<U>>...>();
}
