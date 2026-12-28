export module semantic_attachment_function;
namespace A {
extern "C++" {
template<class T> int twice(T x) { return x + x; }
}
} // namespace A
export using A::twice;
