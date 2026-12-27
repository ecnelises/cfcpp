#pragma pack(push, 4)
struct Item { char tag; int value; };
#pragma pack(pop)
int get(const Item &i) { return i.value; }
