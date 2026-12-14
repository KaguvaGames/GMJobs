// GMJobs: the numbers that stand for memory blocks, in GML and in the C API.
#pragma once

#include "pool.h"

namespace gmjobs
{

std::uint64_t addData(DataPtr d); // 0 = no data
DataPtr findData(std::uint64_t id);
bool removeData(std::uint64_t id);
void removeAllData();

} // namespace gmjobs
