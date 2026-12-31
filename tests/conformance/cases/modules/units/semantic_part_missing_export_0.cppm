export module semantic_part_missing_export:core;

int hidden() { return 42; }
export int value() { return hidden(); }
