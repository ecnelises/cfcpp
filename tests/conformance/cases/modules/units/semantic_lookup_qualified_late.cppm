export module semantic_lookup_qualified_late;
export {
  namespace api {
  inline int pick(long) { return 42; }
  } // namespace api
  template<class T> int run(T x) { return api::pick(x); }
  namespace api {
  inline int pick(int) { return 0; }
  } // namespace api
}
