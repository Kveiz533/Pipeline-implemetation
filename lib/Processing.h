#pragma once

#include "AggregateByKey.h"
#include "AsDataFlow.h"
#include "AsVector.h"
#include "Dir.h"
#include "DropNullOpt.h"
#include "Filter.h"
#include "Join.h"
#include "OpenFiles.h"
#include "Out.h"
#include "Split.h"
#include "SplitExpected.h"
#include "Transform.h"
#include "Write.h"


template <typename Range, typename Adapter>
requires requires(Range&& value, Adapter&& right_adapter) { right_adapter(value); }
auto operator|(Range&& range, Adapter&& adapter) {
    return std::forward<Adapter>(adapter)(std::forward<Range>(range));
}