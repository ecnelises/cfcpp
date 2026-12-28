export module reflect_import_record;
namespace origin {
export struct Item {
  int x;
};
} // namespace origin
namespace api {
export using origin::Item;
}
