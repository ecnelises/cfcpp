template<class T = signed int> struct Box;
enum class Width {
    size = sizeof(Box<>*)
};
