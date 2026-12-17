#pragma once
#include <iostream>
#include<fstream>
#include <string>
#include <vector>
#include "ClsString.h"
#include"clsPerson.h"
#include "Global.h"

using namespace std;



class clsClient :public clsPerson
{
private:

    struct StTransferLog;
   
    enum enMode { EmptyMode, updateMode ,AddNewMode};
    enMode _Mode;
    string _AcountNumber;
    string _PinCode;
    float  _AcountBalance;
    bool   _MarkForDelete = false;
    static clsClient  _ConvertLineToClientObject(string Line, string Seperator = "#//#")
    {
        vector <string>VClientInfo = ClsString::Split(Line, Seperator);
        return clsClient(enMode::updateMode, VClientInfo[0], VClientInfo[1], VClientInfo[2]
            , VClientInfo[3], VClientInfo[4], VClientInfo[5], stod(VClientInfo[6]));
    }
    static clsClient _EmptyObject()
    {
        return clsClient(enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static string _ConverClientObjectToLine(clsClient Client, string Seperator = "#//#")
    {

        string stClientRecord = "";
        stClientRecord += Client.FirstName + Seperator;
        stClientRecord += Client.LastName + Seperator;
        stClientRecord += Client.Email + Seperator;
        stClientRecord += Client.Phone + Seperator;
        stClientRecord += Client.AccountNumber() + Seperator;
        stClientRecord += Client.PinCode + Seperator;
        stClientRecord += to_string(Client.AccountBalance);

        return stClientRecord;

    }
    static void _SaveCleintsDataToFile(vector <clsClient> vClients)
    {

        fstream MyFile;
        MyFile.open("Clients.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsClient& C : vClients)
            {
                if (C._MarkForDelete == false)
                {
                    DataLine = _ConverClientObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }

    }

    static vector <clsClient> _LoadClientDataFromFile()
    {
        vector <clsClient> VData;
        fstream MyFile;
        MyFile.open("Clients.txt", ios::in);
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                VData.push_back(_ConvertLineToClientObject(line));
            }
            MyFile.close();
        }
        return VData;
    }

    static StTransferLog _ConvertTransferLogLineToClientObject(string Line, string Seperator = "#//#")
    {
        vector <string>vTrasferInfo = ClsString::Split(Line, Seperator);
        StTransferLog StData;
        StData.Date_Time = vTrasferInfo[0];
        StData.ClientFrom = vTrasferInfo[1];
        StData.ClientTo = vTrasferInfo[2];
        StData.Amount = stod( vTrasferInfo[3]);
        StData.CFromAccountBalance = stod(vTrasferInfo[4]);
        StData.CToAccountBalance = stod(vTrasferInfo[5]);
        StData.User = vTrasferInfo[6];

        return StData;
    }
     static vector <StTransferLog> _LoadTransferLogRegisterDataFromFile()
    {
        vector <StTransferLog> VStData;
        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::in);
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                VStData.push_back(_ConvertTransferLogLineToClientObject(line));
            }
            MyFile.close();
        }

        return VStData;
    }
    void _Update()
    {
        vector <clsClient> VClientInfo;
        VClientInfo = _LoadClientDataFromFile();
        for (clsClient& C : VClientInfo)
        {
            if (C.AccountNumber() == AccountNumber())
            {
                C = *this;
                break;
            }

        }
        _SaveCleintsDataToFile(VClientInfo);
    }
    void _AddNew()
    {
        _AddNewDataLineToFile(_ConverClientObjectToLine(*this));

    }

    void _AddNewDataLineToFile(string ClientData)
    {
        fstream MyFile;
        MyFile.open("Clients.txt", ios::out|ios::app);//overwrite
        
        if (MyFile.is_open())
        {
           
          MyFile << ClientData << endl;

        }
            MyFile.close();
        
    }
     void _SaveTransferDataToFile(string TransferLogLine)
    {

        fstream MyFile;
        MyFile.open("TransferLog.txt", ios::out |ios::app);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            MyFile << TransferLogLine << endl;
           
        }

        MyFile.close();
    }
     string _ConverTransferObjectToLine(clsClient Client,double Amount, string Seperator = "#//#")
    {

        string Time = clsDate::TimeToString(clsDate::GetSystemTime());
        string Date = clsDate::DateToString(clsDate::GetSystemDate());

        string TransferLog = "";
        TransferLog +=  Date + " - " + Time + Seperator;
        TransferLog += _AcountNumber + Seperator;
        TransferLog += Client.AccountNumber() + Seperator;
        TransferLog += to_string (Amount) + Seperator;
        TransferLog += to_string(_AcountBalance)+ Seperator;
        TransferLog += to_string(Client.AccountBalance) + Seperator;
        TransferLog += CurrentUser.UserName;

        return TransferLog;

    }
public:

    struct StTransferLog
    {
        string Date_Time = "";
        string ClientFrom = "";
        string ClientTo = "";
        double Amount = 0;
        double CFromAccountBalance = 0;
        double CToAccountBalance = 0;
        string User = "";


    };
    clsClient(enMode Mode, string FirstName, string LastName, string Email, string Phone, string AcountNumber, string PinCode, double AcountBalance) :clsPerson(FirstName, LastName, Email, Phone)
    {
        _Mode = Mode;
        _AcountNumber = AcountNumber;
        _PinCode = PinCode;
        _AcountBalance = AcountBalance;
    }
    bool IsEmpty()
    {
        return(_Mode == enMode::EmptyMode);
    }

    string AccountNumber()
    {
        return _AcountNumber;
    }

    void SetPinCode(string PinCode)
    {
        _PinCode = PinCode;
    }

    string GetPinCode()
    {
        return _PinCode;
    }
    __declspec(property(get = GetPinCode, put = SetPinCode)) string PinCode;
    bool IsMarkedForDelete()
    {
        return _MarkForDelete;
    }

    void SetAccountBalance(float AccountBalance)
    {
        _AcountBalance = AccountBalance;
    }

    float GetAccountBalance()
    {
        return _AcountBalance;
    }
    __declspec(property(get = GetAccountBalance, put = SetAccountBalance)) float AccountBalance;

    
    static clsClient Find(string AcountNumber)
    {


        fstream myfile;
        myfile.open("Clients.txt", ios::in);
        if (myfile.is_open())
        {
            string line;
            while (getline(myfile, line))
            {
                clsClient ClientInf = _ConvertLineToClientObject(line);
                if (AcountNumber == ClientInf.AccountNumber())
                {

                    myfile.close();
                    return ClientInf;
                }
            }
            myfile.close();
        }

        return _EmptyObject();
    }

    static clsClient Find(string AcountNumber, string PinCode)
    {


        fstream myfile;
        myfile.open("Clients.txt", ios::in);
        if (myfile.is_open())
        {
            string line;
            while (getline(myfile, line))
            {
                clsClient ClientInf = _ConvertLineToClientObject(line);
                if (AcountNumber == ClientInf.AccountNumber() && AcountNumber == ClientInf.PinCode)
                {
                    myfile.close();

                    return ClientInf;
                }
            }
            myfile.close();
        }

        return _EmptyObject();
    }
    static bool IsClientEXist(string AcountNumber)
    {
        clsClient ClientInfo = clsClient::Find(AcountNumber);
        return !(ClientInfo.IsEmpty());
    }

    enum enSaveResult { SaveSucceded, SaveFaildCosObjectEmpty, svFaildAccountNumberExists};

    enSaveResult Save()
    {
        switch (_Mode)
        {
        case enMode::EmptyMode:

            return enSaveResult::SaveFaildCosObjectEmpty;
            break;
        case enMode::updateMode:

            _Update();
            return enSaveResult::SaveSucceded;
            break;

        case enMode::AddNewMode:

           
                 //This will add new record to file or database
              if (clsClient::IsClientEXist(_AcountNumber))
                {

                return enSaveResult::svFaildAccountNumberExists;

                }
              else
               
              {

                _AddNew();

                //We need to set the mode to update after add new
                _Mode = enMode::updateMode;
                return enSaveResult::SaveSucceded;

              }

           

        }
    }
    bool Delete()
    {
        vector <clsClient> VClient = _LoadClientDataFromFile();
        for (clsClient& C : VClient)
        {
            if (C.AccountNumber() == _AcountNumber)
            {
                C._MarkForDelete = true;
                break;
            }
        }

        _SaveCleintsDataToFile(VClient);
        *this = _EmptyObject();
        return true;
    }

   

    static float GetTotalBalances()
    {

        vector <clsClient>Vclients = _LoadClientDataFromFile();
        float Total_Balances = 0;
        for (clsClient& C : Vclients)
        {
            Total_Balances += C.AccountBalance;
        }
        return Total_Balances;
    }

    static vector<clsClient> GetClientsList()
    {
        return _LoadClientDataFromFile();
    }

    static clsClient GetAddNewClientObject(string AccountNumber)
    {
        return clsClient(enMode::AddNewMode, "", "", "", "", AccountNumber, "", 0);
    }
    bool Depose(double Amount)
    {
        _AcountBalance += Amount;
        Save();
        return true;
    }
    bool Withdrow(double Amount)
    {
        if (_AcountBalance < Amount)
        {
            return false;
        
        }
        else
        {

           _AcountBalance -= Amount;
            Save();
            return true;
        }
    }
    bool Transfer(double Amount,clsClient &DestinationClient)
    {
        if (Amount>AccountBalance)
        {
            return false;
        }
        Withdrow(Amount);
        DestinationClient.Depose(Amount);
        SaveTransferLog(DestinationClient, Amount);
        return true;
    }
    void SaveTransferLog(clsClient DestinationClient, double Amount)
    {
        string TransferLine = _ConverTransferObjectToLine(DestinationClient,Amount);
        _SaveTransferDataToFile(TransferLine);
    }
    static vector <StTransferLog> TransferRegisterLog()
    {

        return  _LoadTransferLogRegisterDataFromFile();
    }
};
