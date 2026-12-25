export module parcels;
namespace detail {
  struct Header { int key; };
  template<class T> struct Item { T value; };
}
export namespace parcel {
  template<class T, int N = 2> struct Row { T elements[N]; };
  template<class T> using Pair = Row<T, 2>;
  template<class T, int N = 1> class Packet final {
  public:
    detail::Header header;
    detail::Item<T> item;
    Row<T, N + 1> row;
    mutable int visits;
  };
  template<class T> struct Twin { T a; T b; };
  template<class T> struct Box { T value; };
  template<class T> struct Crate { Box<T> left; Box<T> right; };
  template<class T> union Slot { T value; long other; };
  template<class T> using Duo = Twin<T>;
}
