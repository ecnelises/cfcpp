export module reflect_import_enitem;
namespace origin {
export enum class E { Item };
}
namespace api {
export using origin::E::Item;
}
