#ifndef TEST_H
#define TEST_H

#include <check.h>

#include "../../graph/graph.h"
#include "../graph_algorithms.h"

Suite* test_depth_first_search(void);
Suite* test_breadth_first_search(void);

#endif
