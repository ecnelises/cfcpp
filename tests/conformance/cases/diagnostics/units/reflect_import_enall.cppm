export module reflect_import_enall;
namespace origin {
export enum class E { Item };
}
namespace api {
export using enum origin::E;
}
