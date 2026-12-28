export module reflect_import_alias;
namespace origin {
export using Item = int;
}
namespace api {
export using origin::Item;
}
