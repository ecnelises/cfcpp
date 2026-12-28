export module reflect_import_chain;
namespace origin {
export inline int item(int x) { return x; }
} // namespace origin
namespace inner {
using origin::item;
}
namespace api {
export using inner::item;
}
