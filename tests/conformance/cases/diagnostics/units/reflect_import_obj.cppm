export module reflect_import_obj;
namespace origin {
export inline int Item = 42;
}
namespace api {
export using origin::Item;
}
