export module semantic_attachment_object;
namespace A {
extern "C++" {
int object = 42;
}
} // namespace A
export using A::object;
