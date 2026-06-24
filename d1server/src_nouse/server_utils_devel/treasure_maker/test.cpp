#include<iostream.h>
#include<fstream.h>

int main(int argc, char** argv)
{
    int m_ItemRatio; // 아이템 자체가 나올 확률
	int m_OptionRatio; // 나온 아이템에 옵션이 붙을 확률
	int ItemClassCount;

	ifstream File(argv[1]);

    File.read((char*)&m_ItemRatio, sizeof(int));
	File.read((char*)&m_OptionRatio, sizeof(int));
	File.read((char*)&ItemClassCount, sizeof(int));

	cout << m_ItemRatio << endl
		 << m_OptionRatio << endl
		 << ItemClassCount << endl;

}


