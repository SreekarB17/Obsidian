#pragma once
#define NOW_EVERYTHING_USES_SNAKE_CASE_BECAUSE_IT_LOOKS_MORE_COMPLICATED_THAN_IT_REALLY_IS_AND_THIS_SHOULD_BE_A_COMMENT_BUT_I_WANT_TO_BE_CONSTANTLY_REMINDED_OF_THIS_ALSO_HOW_LONG_DO_YOU_THINK_THIS_CAN_GO_BEFORE_SOMETHING_GOES_WRONG_BECAUSE_I_THINK_ITS_GOING_PRETTY_LONG_OK_ITS_BEEN_A_FEW_HOURS_SO_IMA_MAKE_THIS_LONGER_ABCDEFGHIJKLMNOPQRSTUVWXYZ_JEFF_BEZOS_AND_THE_BOYS_ON_A_TRIP_TO_MARS_I_NEED_TO_DO_MY_HOMEWORK_BUT_I_DONT_WANT_TO 1
#include <string>
#include <array>
#include <memory>

// OB_PRINT_ERROR
#define null 0
#define notnull(x) x != nullptr
#define default_asset "space.jpg"
#define obdep __declspec(deprecated)
#define mat4identity glm::mat4(1)
#define warn_disable(param) {\
__pragma(warning(push))\
__pragma(warning(disable:param))\
}
#define warn_restore() __pragma(warning(pop))
#define bound_check(a, b, c) a < b && b < c
#define check_return _Check_return_
// TODO: Replace all instances of this with std::shared_ptr
#define shptr std::shared_ptr
typedef uint32_t uint;
typedef const std::string& const_string;


namespace ob {
	//extern bool err_all;
	void ob_err(const_string message);
}