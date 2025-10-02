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
concept IsFunctor = requires(Range&& range, Adapter&& adapter) {
    adapter(range);
};

template <typename Range, typename Adapter>
auto operator|(Range&& range, Adapter&& adapter) requires IsFunctor<Range, Adapter> {
    return adapter(range);
}