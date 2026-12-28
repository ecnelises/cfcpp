export module semantic_attachment_template;
namespace A {
extern "C++" {
template<class T> struct Cell {
  T data;
};
}
} // namespace A
export using A::Cell;
