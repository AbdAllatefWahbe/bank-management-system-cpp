#pragma once
#include <fstream>
#include <vector>
#include "clsDate.h"
#include "ClsString.h"
#include "clsPerson.h"
#include "clsUtil.h";
class clsUser :public clsPerson
{
private:
	enum enMode { EmptyMode, updateMode, AddNewMode };
	enMode _Mode;
	string _UserName;
    string _Password;
    string _dateAndtime;
	int    _permissions;
    bool   _MarkForDelete=false;

    static clsUser  _ConvertLineToUserObject(string Line, string Seperator = "#//#")
    {
        vector <string> VClientInfo = ClsString::Split(Line, Seperator);
        return clsUser (enMode::updateMode, VClientInfo[0], VClientInfo[1], VClientInfo[2]
            , VClientInfo[3], VClientInfo[4], clsUtil::DecryptText(VClientInfo[5],5), stod(VClientInfo[6]));
    }
    static clsUser  _ConvertLineToUserRegisterObject(string Line, string Seperator = "#//#")
    {
        vector <string> VClientInfo = ClsString::Split(Line, Seperator);
        return clsUser(enMode::updateMode, VClientInfo[0], VClientInfo[1], clsUtil::DecryptText(VClientInfo[2], 5), stod(VClientInfo[3]));
    }
    static clsUser _EmptyObject()
    {
        return clsUser (enMode::EmptyMode, "", "", "", "", "", "", 0);
    }

    static string _ConverUserObjectToLine(clsUser User, string Seperator = "#//#")
    {

        string stUserRecord = "";
        stUserRecord += User.FirstName + Seperator;
        stUserRecord += User.LastName + Seperator;
        stUserRecord += User.Email + Seperator;
        stUserRecord += User.Phone + Seperator;
        stUserRecord += User.UserName+Seperator;
        stUserRecord += clsUtil::EncryptText( User.Password,5) + Seperator;
        stUserRecord += to_string (User.Permissions);
        return stUserRecord;

    }

     string _ConverUserRegistObjectToLine( string Seperator = "#//#")
    {
        string Time = clsDate::TimeToString(clsDate::GetSystemTime());
        string Date = clsDate::DateToString(clsDate::GetSystemDate());

        string stUserRecord = "";
        stUserRecord += Date + " - " + Time+ Seperator;
        stUserRecord += _UserName + Seperator;
        stUserRecord += clsUtil::EncryptText(_Password,5) + Seperator;
        stUserRecord += to_string(_permissions);
        return stUserRecord;

    }
     void _SaveUserRegisterDataToFile(string User)
    {

        fstream MyFile;
        MyFile.open("Register.txt", ios::out |ios::app);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            
              MyFile << User << endl;
              MyFile.close();
        }

    }
    static void _SaveUsersDataToFile(vector <clsUser> vUsers)
    {

        fstream MyFile;
        MyFile.open("Users.txt", ios::out);//overwrite

        string DataLine;

        if (MyFile.is_open())
        {
            for (clsUser& C : vUsers)
            {
                if (C._MarkForDelete == false)
                {
                    DataLine = _ConverUserObjectToLine(C);
                    MyFile << DataLine << endl;
                }
            }
            MyFile.close();
        }

    }
    static vector <clsUser> _LoadUsersDataFromFile()
    {
        vector <clsUser> VData;
        fstream MyFile;
        MyFile.open("Users.txt", ios::in);
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                VData.push_back(_ConvertLineToUserObject(line));
            }
            MyFile.close();
        }
        return VData;
    }

    static vector <clsUser> _LoadUsersRegisterDataFromFile()
    {
        vector <clsUser> VData;
        fstream MyFile;
        MyFile.open("Register.txt", ios::in);
        if (MyFile.is_open())
        {
            string line;
            while (getline(MyFile, line))
            {
                VData.push_back(_ConvertLineToUserRegisterObject(line));
            }
            MyFile.close();
        }
        return VData;
    }

    void _Update()
    {
        vector <clsUser> VClientInfo;
        VClientInfo = _LoadUsersDataFromFile();
        for (clsUser& C : VClientInfo)
        {
            if (C.UserName == _UserName)
            {
                C = *this;
                break;
            }

        }
        _SaveUsersDataToFile(VClientInfo);
    }
    void _AddNew()
    {
        _AddNewDataLineToFile(_ConverUserObjectToLine(*this));

    }

    void _AddNewDataLineToFile(string ClientData)
    {
        fstream MyFile;
        MyFile.open("Users.txt", ios::out | ios::app);//overwrite

        if (MyFile.is_open())
        {

            MyFile << ClientData <<endl;

        }
        MyFile.close();

    }
    public:

        enum enPermissions {
            eAll = -1, pListClients = 1, pAddNewClient = 2, pDeleteClient = 4,
            pUpdateClients = 8, pFindClient = 16, pTranactions = 32, pManageUsers = 64 ,pLoginfRegister=128
        };

        clsUser(enMode Mode, string FirstName, string LastName,
   string Email, string Phone, string UserName, string Password,int Permissions) : clsPerson(FirstName, LastName, Email, Phone)

        {
            _Mode = Mode;
            _UserName = UserName;
            _Password = Password;
            _permissions = Permissions;
        }
        clsUser(enMode Mode, string DateAndTime, string UserName, string Password, int Permissions) : clsPerson("", "", "", "")

        {
            _Mode = Mode;
            _UserName = UserName;
            _Password = Password;
            _permissions = Permissions;
            _dateAndtime = DateAndTime;
        }
        bool IsEmpty()
        {
            return (_Mode == enMode::EmptyMode);
        }

        bool MarkedForDeleted()
        {
            return _MarkForDelete;
        }

        string GetUserName()
        {
            return _UserName;
        }

        void SetUserName(string UserName)
        {
            _UserName = UserName;
        }

        __declspec(property(get = GetUserName, put = SetUserName)) string UserName;

        void SetPassword(string Password)
        {
            _Password = Password;
        }

        string GetPassword()
        {
            return _Password;
        }
        __declspec(property(get = GetPassword, put = SetPassword)) string Password;

        void SetPermissions(int Permissions)
        {
            _permissions = Permissions;
        }

        int GetPermissions()
        {
            return _permissions;
        }
        __declspec(property(get = GetPermissions, put = SetPermissions)) int Permissions;

        void SetDateAndTime( string DateAndTime)
        {
            _dateAndtime = DateAndTime;
        }

        string GetDateAndTime()
        {
            return _dateAndtime;
        }
        __declspec(property(get = GetDateAndTime, put = SetDateAndTime)) string DateAndTime;

        static clsUser Find(string UserName)
        {
            fstream MyFile;
            MyFile.open("Users.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsUser User = _ConvertLineToUserObject(Line);
                    if (User.UserName == UserName)
                    {
                        MyFile.close();
                        return User;
                    }
                }

                MyFile.close();

            }

            return _EmptyObject();
        }

        static clsUser Find(string UserName, string Password)
        {

            fstream MyFile;
            MyFile.open("Users.txt", ios::in);//read Mode

            if (MyFile.is_open())
            {
                string Line;
                while (getline(MyFile, Line))
                {
                    clsUser User = _ConvertLineToUserObject(Line);
                    if (User.UserName == UserName &&  User.Password == Password)
                    {
                        MyFile.close();
                        return User;
                    }

                }

                MyFile.close();

            }
            return _EmptyObject();
        }

        enum enSaveResults { svFaildEmptyObject = 0, svSucceeded = 1, svFaildUserExists = 2 };

        enSaveResults Save()
        {

            switch (_Mode)
            {
            case enMode::EmptyMode:
            {
                if (IsEmpty())
                {
                    return enSaveResults::svFaildEmptyObject;
                }
            }

            case enMode::updateMode:
            {
                _Update();
                return enSaveResults::svSucceeded;

                break;
            }

            case enMode::AddNewMode:
            {
                //This will add new record to file or database
                if (clsUser::IsUserExist(_UserName))
                {
                    return enSaveResults::svFaildUserExists;
                }
                else
                {
                    _AddNew();
                    //We need to set the mode to update after add new
                    _Mode = enMode::updateMode;
                    return enSaveResults::svSucceeded;
                }

                break;
            }
            }

        }

        static bool IsUserExist(string UserName)
        {

            clsUser User = clsUser::Find(UserName);
            return (!User.IsEmpty());
        }

        bool Delete()
        {
            vector <clsUser> _vUsers;
            _vUsers = _LoadUsersDataFromFile();

            for (clsUser& U : _vUsers)
            {
                if (U.UserName == _UserName)
                {
                    U._MarkForDelete = true;
                    break;
                }

            }

            _SaveUsersDataToFile(_vUsers);

            *this = _EmptyObject();

            return true;

        }

        static clsUser GetAddNewUserObject(string UserName)
        {
            return clsUser(enMode::AddNewMode, "", "", "", "", UserName, "", 0);
        }

        static vector <clsUser> GetUsersList()
        {
            return _LoadUsersDataFromFile();
            
        }
        
        bool CheckAccessPermisions(enPermissions permision)
        {
            if (permision==enPermissions::eAll)
            {
                return true;
            }
            if ((this->Permissions & permision)== permision)
            {
                return true;
            }
            else
            {
                return false;
            }
        }


         void UsersRegister()
        {
            string CurrentUser1= _ConverUserRegistObjectToLine();
            _SaveUserRegisterDataToFile(CurrentUser1);
        }
         static vector <clsUser> GetUsersRegisterList()
         {
             return _LoadUsersRegisterDataFromFile();

         }
};


