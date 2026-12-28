export module reflect_import_concept;
namespace origin {
export template<class T>
concept Item = true;
}
namespace api {
export using origin::Item;
}
