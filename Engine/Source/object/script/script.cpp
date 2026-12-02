#include "object/script/script.h"


script::~script() {



}

const char* script::getFunctionString(functionName name) {
	
	return functionNameLookupTable[name];

}
	