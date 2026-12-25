export module semantic_namespaces;

export namespace api {
inline namespace v2 {
int value = 20;
int compute(int x) { return x + value; }
struct Pair {
  int a = 1;
  int b = 2;
};
} // namespace v2
} // namespace api

export namespace current = api::v2;
