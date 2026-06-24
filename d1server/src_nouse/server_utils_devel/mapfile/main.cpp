#include <iostream>
#include <fstream>

typedef unsigned char BYTE;

const int szint = sizeof(int);
const int szBYTE = sizeof(BYTE);

int main(int argc, char** argv)
{
	if (argc != 3)
	{
		cout << argv[0] << " [input filename] [output filename]" << endl;
		return -1;
	}
	
	ifstream input(argv[1], ios::in | ios::binary);
	ofstream output(argv[2], ios::out | ios::binary | ios::trunc);

	int size = 0;
	input.read(&size, szint);

	output.write(&size, szint);

	BYTE left, top, right, bottom;

	BYTE level = 0x04;

	for (int i=0; i<size; i++)
	{
		input.read(&left, szBYTE);
		input.read(&top, szBYTE);
		input.read(&right, szBYTE);
		input.read(&bottom, szBYTE);

		output.write(&level, szBYTE);
		output.write(&left, szBYTE);
		output.write(&top, szBYTE);
		output.write(&right, szBYTE);
		output.write(&bottom, szBYTE);
	}

	input.close();
	output.close();

	return 0;
}
