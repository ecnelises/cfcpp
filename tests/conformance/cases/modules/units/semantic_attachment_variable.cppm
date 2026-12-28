export module semantic_attachment_variable;
namespace A {
extern "C++" {
template<class T> inline constexpr int value = 42;
}
} // namespace A
export using A::value;
