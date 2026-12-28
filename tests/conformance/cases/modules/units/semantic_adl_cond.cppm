export module semantic_adl_cond;

export template<class T> int run(T x) {
  return requires { pick(x); } ? 40 : 2;
}
