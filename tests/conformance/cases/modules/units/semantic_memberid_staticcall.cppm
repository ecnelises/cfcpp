export module semantic_memberid_staticcall;
export template<class T> constexpr int eval(T &x) {
  return x->template run<9>(3);
}
