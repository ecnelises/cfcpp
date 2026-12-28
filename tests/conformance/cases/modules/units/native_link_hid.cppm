export module named.hid;
namespace impl {
int answer(int n) { return n + 1; }
} // namespace impl
export int public_api(int n) { return impl::answer(n); }
