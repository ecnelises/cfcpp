export module reflect_import_template;
namespace origin {
export template<class T> struct Item {
  T x;
};
} // namespace origin
namespace api {
export using origin::Item;
}
