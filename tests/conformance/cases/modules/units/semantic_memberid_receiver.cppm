export module semantic_memberid_receiver;
export template<class T> constexpr int eval(T &x) {
  return x.template run<19>(2);
}
