#include <iostream>
#include <fstream>
#include <string>
#include <stdio.h>
#include "StringStream.h"
#include "Utility.h"

using namespace std;

bool isVampireItem(int itemClass)
{
	if (itemClass == 18 || itemClass == 19 || itemClass == 20 || itemClass == 21)
	{
		return true;
	}

	return false;
}

int main(int argc, char** argv)
{
	if (argc != 5)
	{
		cout << "need argument" << endl;
		return 0;
	}

	ifstream infile(argv[1], ios::in);
	ofstream outfile(argv[2], ios::out | ios::trunc);

	int item_ratio = atoi(argv[3]);
	int option_ratio = atoi(argv[4]);

	char buf[10000];

	uint classIndex = 0;

	outfile << "BEGIN_TREASURE (" << itos(item_ratio) << "," << itos(option_ratio) << ")" << endl;
	outfile << "\tBEGIN_ITEM_CLASS (SWORD,4000)" << endl;

	while (!infile.eof())
	{
		infile.getline(buf, 10000);

		StringStream msg;

		string text = string(buf);
		if (text.size() == 0) continue;

		uint a = 0;
		uint b = 0;
		uint index = 0;
		
		bool bOutput = true;

		while (a < text.size() && b < text.size())
		{
			a = text.find_first_of(',', b);
			string substring = text.substr(b, a-b);
			substring = trim(substring);

			if (index == 0 && substring == "รัวี")
			{
				bOutput = false;
			}
			if (index == 0 && substring == "ItemType")
			{
				bOutput = false;
			}
			if (index == 2)
			{
				uint pos = substring.find_first_of("STR", 0);
				if (pos != string::npos)
					bOutput = false;
			}

			if (index == 0)
			{
				if (substring == "รัวี")
				{
					switch (classIndex)
					{
						case 0:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (BLADE,4000)\n";
							break;
						case 1:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (SMG,2500)\n";
							break;
						case 2:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (AR,2500)\n";
							break;
						case 3:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (SG,2500)\n";
							break;
						case 4:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (SR,2500)\n";
							break;
						case 5:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (CROSS,3000)\n";
							break;
						case 6:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (MACE,3000)\n";
							break;
						case 7:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (HELM,5000)\n";
							break;
						case 8:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (COAT,1500)\n";
							break;
						case 9:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (BELT,3000)\n";
							break;
						case 10:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (GLOVE,5000)\n";
							break;
						case 11:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (TROUSER,1500)\n";
							break;
						case 12:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (SHOES,5000)\n";
							break;
						case 13:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (SHIELD,3000)\n";
							break;
						case 14:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (NECKLACE,3000)\n";
							break;
						case 15:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (BRACELET,3000)\n";
							break;
						case 16:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (RING,3000)\n";
							break;
						case 17:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (VAMPIRE_COAT,2000)\n";
							break;
						case 18:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (VAMPIRE_NECKLACE,3000)\n";
							break;
						case 19:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (VAMPIRE_BRACELET,3000)\n";
							break;
						case 20:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (VAMPIRE_RING,3000)\n";
							break;
						case 21:
							outfile << "\tEND_ITEM_CLASS\n";
							outfile << "\tBEGIN_ITEM_CLASS (POTION,34000)\n";
							break;
						case 22:
							outfile << "\tEND_ITEM_CLASS\n";
							break;
					}

					classIndex++;
				}
			}

			if (substring.size() > 0)
			{
				switch (index)
				{
					case  0: msg << "\t\t<(" << substring; break;
					case  1: 
						if (classIndex == 22)
						{
							 msg << "," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						else
						{
							 msg << "," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case  2: msg << "(STR+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  3: msg << "(STR+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  4: msg << "(STR+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  5: msg << "(STR+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  6: msg << "(STR+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  7: msg << "(DEX+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  8: msg << "(DEX+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case  9: msg << "(DEX+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 10: msg << "(DEX+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 11: msg << "(DEX+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 12: msg << "(INT+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 13: msg << "(INT+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 14: msg << "(INT+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 15: msg << "(INT+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 16: msg << "(INT+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 17: msg << "(HP+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 18: msg << "(HP+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 19: msg << "(HP+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 20: msg << "(HP+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 21: msg << "(HP+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 22:
						if (!isVampireItem(classIndex))
						{
							 msg << "(MP+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 23: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MP+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 24: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MP+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 25: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MP+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 26: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MP+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 27: msg << "(HPSTL+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 28: msg << "(HPSTL+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 29: msg << "(HPSTL+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 30: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPSTL+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 31: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPSTL+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 32:
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPSTL+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 33: msg << "(HPRGN+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 34: msg << "(HPRGN+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 35: msg << "(HPRGN+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 36: 
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPRGN+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 37:
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPRGN+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 38:
						if (!isVampireItem(classIndex))
						{
							 msg << "(MPRGN+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")";
						}
						break;
					case 39: msg << "(TOHIT+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 40: msg << "(TOHIT+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 41: msg << "(TOHIT+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 42: msg << "(TOHIT+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 43: msg << "(TOHIT+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 44: msg << "(DEF+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 45: msg << "(DEF+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 46: msg << "(DEF+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 47: msg << "(DEF+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 48: msg << "(DEF+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 49: msg << "(DAM+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 50: msg << "(DAM+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 51: msg << "(DAM+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 52: msg << "(DAM+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 53: msg << "(DAM+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 54: msg << "(PRO+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 55: msg << "(PRO+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 56: msg << "(PRO+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 57: msg << "(PRO+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 58: msg << "(PRO+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 59: msg << "(DUR+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 60: msg << "(DUR+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 61: msg << "(DUR+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 62: msg << "(DUR+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 63: msg << "(DUR+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 64:
						if (!isVampireItem(classIndex))
						{
							msg << "(PORES+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; 
						}
						break;
					case 65: 
						if (!isVampireItem(classIndex))
						{
							msg << "(PORES+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; 
						}
						break;
					case 66: 
						if (!isVampireItem(classIndex))
						{
							msg << "(PORES+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; 
						}
						break;
					case 67: msg << "(ACRES+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 68: msg << "(ACRES+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 69: msg << "(ACRES+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 70: msg << "(CURES+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 71: msg << "(CURES+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 72: msg << "(CURES+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 73: msg << "(BLRES+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 74: msg << "(BLRES+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 75: msg << "(BLRES+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 76: msg << "(VIS+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 77: msg << "(VIS+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 78: msg << "(VIS+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					//case 79: msg << "(VIS+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					//case 80: msg << "(VIS+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 81: msg << "(ASPD+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 82: msg << "(ASPD+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 83: msg << "(ASPD+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 84: msg << "(ASPD+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 85: msg << "(ASPD+5," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 86: msg << "(CRI+1," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 87: msg << "(CRI+2," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 88: msg << "(CRI+3," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 89: msg << "(CRI+4," << itos( (int)(atof(substring.c_str())*1000.0) ) << ")"; break;
					case 90: msg << "(CRI+5," << itos( (int)( atof(substring.c_str())*1000.0 ) ) << ")"; break;
					default: break;
				}
			}
			else
			{
			}

			b = a+1;
			index++;
		}

		msg << ">\n";

		if (bOutput)
		{
			string final_msg = msg.toString();
			uint posa = final_msg.find_first_of('<', 0);
			uint posb = final_msg.find_first_of('>', 0);

			if (posa != string::npos && posb != string::npos)
			{
				if ((posb - posa) > 5)
					outfile << final_msg; 
			}
		}
	}

	outfile << "END_TREASURE" << endl;

	infile.close();
	outfile.close();

	return 0;
}

