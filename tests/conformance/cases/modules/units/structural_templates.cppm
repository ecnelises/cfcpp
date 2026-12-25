export module structural_templates;
export struct Point {
  int x;
  int y;
};
export struct TaggedPtr {
  int delta;
  const int *ptr;
};
export int base_counter = 40;
export template <Point P> struct Box {
  int delta = 1;
};
export template <Point P> using BoxAlias = Box<P>;
export template <TaggedPtr P> struct PtrBox {
  int delta = 1;
};
export using BoundBox = Box<Point{20, 22}>;
export using BoundPtrBox = PtrBox<TaggedPtr{2, &base_counter}>;
export int read_boxes(BoundBox b, BoundPtrBox pb) {
  return base_counter + b.delta + pb.delta;
}
