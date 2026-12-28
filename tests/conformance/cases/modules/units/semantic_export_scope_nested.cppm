export module semantic_export_scope_nested;
export namespace wire {
struct Packet {
  struct Body {
    static int n;
  };
};
int Packet::Body::n = 42;
} // namespace wire
