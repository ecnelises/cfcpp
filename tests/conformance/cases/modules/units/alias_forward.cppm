export module alias_forward;
export import alias_origin;
export namespace numbers {
  using Current = Index;
  Offset twice(Current n) { return at(&n) * 2; }
}
