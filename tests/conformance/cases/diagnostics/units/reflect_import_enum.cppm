export module reflect_import_enum;
namespace origin {
export enum class Item { A };
}
namespace api {
export using origin::Item;
}
