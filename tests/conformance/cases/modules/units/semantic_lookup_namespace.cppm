export module semantic_lookup_namespace;
namespace api {
template<class T> int pick(T) { return 0; }
} // namespace api
export namespace api {
template<class T> int run(T x) { return pick(x); }
} // namespace api
