export module semantic_part_strref;
export import :core;

export int read(const char (&name)[2]) { return name[0]; }
