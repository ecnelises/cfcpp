export module semantic_lookup_qualified;
namespace api {
template<class T> int pick(T) { return 42; }
} // namespace api
export template<class T> int run(T x) { return api::pick(x); }
