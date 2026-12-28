export module reflect_import_ctype;
namespace origin {
extern "C++" {
struct Item {};
}
} // namespace origin
namespace api {
export using origin::Item;
}
