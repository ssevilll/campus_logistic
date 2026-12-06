#include "Common.h"

using namespace std;

#include <stdexcept>
void require(bool ok, const string &msg)
{
    if (!ok)
        throw runtime_error(msg);
}
