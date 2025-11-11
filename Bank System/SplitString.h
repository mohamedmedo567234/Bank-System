#pragma once
#include<iostream>
#include<vector>
#include<string>

using namespace std;

namespace SplitText
{

	vector<string> SplitText(string Text, string Delim)
	{
		vector <string>vtext;
		string Word;
		short pos = 0;
		while ((pos = Text.find(Delim)) != Text.npos)
		{
			Word = Text.substr(0, pos);
			if (Word != "")
			{
				vtext.push_back(Word);
			}
			Text.erase(0, pos + Delim.length());
		}
		if (Text != "")
		{
			vtext.push_back(Text);
		}

		return vtext;
	}





}
