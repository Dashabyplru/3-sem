#include "stdafx.h"

namespace Out{
void getout(wchar_t out[], In::IN in_inf) {

	std::ofstream fileout(out, std::ios::binary);

	if (fileout.is_open()) {

		for (int i = 0; i < in_inf.size; i++) {
			fileout.put((char)in_inf.text[i]);
		}
	}
	fileout.close();
}


void writeError(wchar_t out[], Error::ERROR error) {
    std::ofstream fileout(out, std::ios::binary); 
    if (fileout.is_open()) {
        fileout << "Ошибка " << error.id << ": " << error.message;
        if (error.inext.line != -1 || error.inext.col != -1) {
            fileout << ", строка " << error.inext.line
                << ", позиция " << error.inext.col;
        }
        fileout << std::endl;
        fileout.close();
    }
}
}
