#pragma once
#include <fstream>
#include <vector>
#include <iostream>
#include <string>
#include  "ClsString.h"
using namespace std;
class clsCurrency
{
private:
	enum  enmode{eEmptyMode=0,eUpdateMode=1};
	enmode _mode;

	string _country;
	string _CurrencyName;
	string _CurrencyCode;
	float _Rate;

	static clsCurrency _ConvertLineToObgect( string Line, string Seperator = "#//#")
	{
		vector <string> VCurrncy = ClsString::Split(Line, Seperator);
		return clsCurrency(enmode::eUpdateMode, VCurrncy[0], VCurrncy[1], VCurrncy[2]
			, stod( VCurrncy[3]));

	}
	static clsCurrency _GetEtmpyCurrncyObject()
	{
		return clsCurrency(enmode::eEmptyMode, "", "", "", 0);
	}
	static string _ConvertCurrencyObjectToLine(clsCurrency Currency, string Seperator = "#//#")
	{
		string CurrencyLine = "";
		CurrencyLine += Currency.Country() + Seperator;
		CurrencyLine += Currency.CurrencyCode() + Seperator;
		CurrencyLine += Currency.CurrencyName() + Seperator;
		CurrencyLine += to_string( Currency.Rate());
		return CurrencyLine;

	}
	static vector <clsCurrency> _LoadCurrencyDataFromFile()
	{
		vector <clsCurrency> Vcurrncy;
		clsCurrency Currency=_GetEtmpyCurrncyObject();
		fstream Myfile;
		Myfile.open("Currencies.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			while (getline(Myfile,Line))
			{
				Currency = _ConvertLineToObgect(Line);
				Vcurrncy.push_back(Currency);
			}
			Myfile.close();
		}
		return Vcurrncy;
	 }
	static void _SaveDataToFile(vector <clsCurrency> Vcurrency)
	{
		fstream Myfile;
		Myfile.open("Currencies.txt", ios::in);
		if (Myfile.is_open())
		{
			string Line;
			for (clsCurrency& C : Vcurrency)
			{
				
				Line = _ConvertCurrencyObjectToLine(C);
				Myfile << Line << endl;
				
			}

			Myfile.close();
		}

	}
	

    void _Update()
	{
		vector <clsCurrency> Vcurrncy=_LoadCurrencyDataFromFile();
		fstream Myfile;
		Myfile.open("Currencies.txt", ios::in);
		if (Myfile.is_open())
		{
			for (clsCurrency& C : Vcurrncy)
			{
				if (C.CurrencyCode() == CurrencyCode())
				{
					C = *this;
				}
			}
			_SaveDataToFile(Vcurrncy);
			Myfile.close();
		}
	}
public:

	clsCurrency(enmode Mode, string Country, string CurrensyCode, string CurrensyName,float Rate)
	{
		_mode = Mode;
		_country=Country;
		_CurrencyName= CurrensyName;
		_CurrencyCode=CurrensyCode;
		_Rate=Rate;
	}
	bool IsEmpty()
	{
		return (_mode == enmode::eEmptyMode);
	}
	string Country()
	{
		return _country;
	}
	string CurrencyCode()
	{
		return _CurrencyCode;
	}

	string CurrencyName()
	{
		return _CurrencyName;
	}
	void UpdateRate(float  NewRate)
	{
		_Rate = NewRate;
		_Update();
	}
	float Rate()
	{
		return _Rate;
	}

	static clsCurrency FindCurrencyByCode(string CurrencyCode)
	{
		vector <clsCurrency> Vcurrency = _LoadCurrencyDataFromFile();
		for (clsCurrency& C : Vcurrency)
		{
			if (C.CurrencyCode()==ClsString::UpperAllString( CurrencyCode))
			{
				return C;
			}
		}
		return _GetEtmpyCurrncyObject();

	}
	 
	static clsCurrency FindCurrencyByCountry(string Country)
	{
		vector <clsCurrency> Vcurrency = _LoadCurrencyDataFromFile();
		for (clsCurrency& C : Vcurrency)
		{
			if (ClsString::UpperAllString(C.Country()) == ClsString::UpperAllString(Country))
			{
				return C;
			}
		}
		return _GetEtmpyCurrncyObject();

	}
	static bool IsCurrencyExists(string CurrencyCode)
	{
		clsCurrency C1 = FindCurrencyByCode(CurrencyCode);
		return  (!C1.IsEmpty());
	}

	static vector <clsCurrency> GetCurrenciesList()
	{
        vector <clsCurrency> Vcurrncy = _LoadCurrencyDataFromFile();
		return Vcurrncy;
	}

	float ConvertToUSDolar(float Amount)
	{
		return (float)Amount / Rate();
	}

	float ConvertToAnotherCurrency(float Amount ,clsCurrency Currency2)
	{
		float Result;
		Result = ConvertToUSDolar(Amount);

		if ( Currency2.CurrencyCode() == "USD")
		{
			return Result;
		}

		Result = Result * Currency2.Rate();
		return Result;
	}

};

