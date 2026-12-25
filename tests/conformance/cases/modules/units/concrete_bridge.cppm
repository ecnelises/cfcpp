export module concrete_bridge;
export import concrete;
export namespace bridge {
int total(const api::Box<int, 2> &b) { return api::read_ref(b); }
} // namespace bridge
