namespace other {
constexpr int fun(int) { return 42; }
} // namespace other
namespace api {
using namespace other;
}
