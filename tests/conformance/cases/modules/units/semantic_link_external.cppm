export module semantic_link_external;
namespace detail {
extern "C" {
int input = 20;
int twice(int a) { return 2 * a; }
}
extern "C++" {
int offset = 2;
int add(int x) { return x + offset; }
}
} // namespace detail
namespace api {
export using detail::input, detail::twice, detail::add;
}
