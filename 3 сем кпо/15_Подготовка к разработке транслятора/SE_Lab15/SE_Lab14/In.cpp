#include "stdafx.h"


namespace In
{
	IN getin(wchar_t infile[]) {
		
		IN in_inf;
		int table[256] = IN_CODE_TABLE;
		in_inf.lines = 1;
		in_inf.size = 0;
		in_inf.ignor = 0;
		for (int i = 0; i < 256; i++) {
			in_inf.code[i] = table[i];
		}

		std::ifstream in_file(infile, std::ios::binary);

		if (!in_file.is_open()) {
			throw ERROR_THROW(110);
		}
		char chr;
		int col = 1;
		int pos = 0;
		in_inf.text = new unsigned char[IN_MAX_LEN_TEXT];
        while (in_file.get(chr)) {
            bool is_end_of_line = false;
            bool is_t_or_sr = true;

            unsigned u_chr = (unsigned char)chr;

            if (in_inf.size > IN_MAX_LEN_TEXT) {
                throw ERROR_THROW(113);
            }

            int current_col = col;

            if (in_inf.code[u_chr] == IN::F) {
                throw ERROR_THROW_IN(111, in_inf.lines, current_col); 
            }

            if (in_inf.code[u_chr] == IN::I) {
                in_inf.ignor++;
                is_t_or_sr = false;
            }


            if (u_chr == '\n') {
                is_end_of_line = true;
            }

            if (is_t_or_sr) {
                if (in_inf.code[u_chr] != IN::T) {
                    u_chr = in_inf.code[u_chr]; 
                }
                in_inf.text[pos] = u_chr;
                pos++;
                in_inf.size++;

            }


            if (is_end_of_line) {
                in_inf.lines++;
                col = 1;
            }
            else {
                col++;
            }
        }

		in_inf.text[pos] = '\0';
		in_file.close();

		return in_inf;
	}
};