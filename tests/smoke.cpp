#include <UIlib.h>
#include <cstdio>

#ifdef UILIB_EXPORTS
#error UILIB_EXPORTS must not propagate to consumers
#endif

int main()
{
    DuiLib::CDuiXmlDocument document;
    if (!document.load_string(_T("<Window><Button/></Window>"))) {
        return 1;
    }
    std::puts("DuiLib public XML API OK");
    return 0;
}
