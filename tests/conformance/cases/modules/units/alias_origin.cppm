export module alias_origin;
namespace numbers {
  using Hidden = long;
  export using Index = int;
  export using Offset = int;
  export using Pointer = const Index *;
  export Index at(Pointer p) { return *p; }
}
