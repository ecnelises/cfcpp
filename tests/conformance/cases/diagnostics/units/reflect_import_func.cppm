export module reflect_import_func;
namespace origin {
export inline int Item(int x) { return x; }
} // namespace origin
namespace api {
export using origin::Item;
}
