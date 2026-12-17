#pragma once

enum lang_error_t
{
    T_OK                        = 0,
    T_NULL_POINT_FROM_CALLOC    = 1,
    T_NULL_POINT_ON_STRUCT      = 2,
    T_NULL_NODE_GIVEN           = 3,
    T_NULL_FILE_POINT           = 4,
    T_CANNOT_OPEN_FILE          = 5,
    T_WRONG_SIZE                = 6,
    T_TREE_WITH_CYCLE           = 9,
    T_EMPTY_FILE                = 10,
    T_WRONG_CAPACITY            = 11,
    T_SYNT_ERROR                = 12
};
