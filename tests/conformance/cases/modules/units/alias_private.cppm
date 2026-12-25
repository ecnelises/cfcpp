export module alias_private;
import alias_origin;
export namespace numbers {
  using Public = Index;
  Public twice(Public n) { return at(&n) * 2; }
}
