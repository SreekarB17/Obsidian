#include "obCore.h"
#include <iostream>


void ob::ob_err(const_string message)
{
#ifndef OB_PRINT_ERROR
	std::cout << "[OB] " + message;
#endif // !OB_PRINT_ERROR
}