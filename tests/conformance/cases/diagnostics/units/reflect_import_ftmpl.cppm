export module reflect_import_ftmpl;
namespace origin {
export template<class T> int Item(T x) { return x; }
} // namespace origin
namespace api {
export using origin::Item;
}
