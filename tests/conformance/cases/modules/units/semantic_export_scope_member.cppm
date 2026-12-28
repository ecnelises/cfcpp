export module semantic_export_scope_member;
export namespace tools {
struct Config {
  static int step;
};
int Config::step = 42;
} // namespace tools
