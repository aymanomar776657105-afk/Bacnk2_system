#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
using namespace std;
string const FILE_NAME = "Clint File.txt"; // وهذا التعبير ايضا صحيح const string FILE_NAME = "Clint File.txt";
struct sClints
{
    string Acount_Number;
    string PIN_Code;
    string Clint_Name;
    string Phone_Number;
    string Acount_Balnce;
    bool MarkForDelet = false;
};
enum enMainMenueScreen
{
    ShowClint = 1,
    Add_Clint = 2,
    Delet_Clint = 3,
    Update_Clint = 4,
    Find_Clint = 5,
    Transaction = 6,
    Exit = 7
};
enum enTrancsactions
{
    DEPOSIT = 1,
    WHITHDROW = 2,
    TOTAL_BALNCE = 3,
    MAIN_MENUE = 4
};
vector<string> Split_Words(string s1, string delima = " ")
{
    vector<string> vword;
    short pos = 0;
    string word;
    while ((pos = s1.find(delima)) != std::string::npos)
    {
        word = s1.substr(0, pos);
        if (word != "")
        {
            vword.push_back(word);
        }
        s1.erase(0, pos + delima.length());
    }
    if (s1 != "")
    {
        vword.push_back(s1);
    }
    return vword;
}
sClints Convert_From_Line_To_Record(string s1, string Supster = "  ")
{
    vector<string> vword;
    sClints clint;
    vword = Split_Words(s1, Supster);
    clint.Acount_Number = vword[0];
    clint.PIN_Code = vword[1];
    clint.Clint_Name = vword[2];
    clint.Phone_Number = vword[3];
    clint.Acount_Balnce = vword[4];
    return clint;
}
vector<sClints> Load_Data_From_File(string FileName)
{
    fstream MyFile;
    vector<sClints> vClints;
    MyFile.open(FileName, ios::in);
    if (MyFile.is_open())
    {
        string Line;
        sClints clint;
        while (getline(MyFile, Line))
        {
            clint = Convert_From_Line_To_Record(Line, "  ");
            vClints.push_back(clint);
        }
        MyFile.close();
    }
    return vClints;
}
void Print_Record(sClints clint)
{
    cout << "|" << left << setw(15) << clint.Acount_Number;
    cout << "|" << left << setw(10) << clint.PIN_Code;
    cout << "|" << left << setw(30) << clint.Clint_Name;
    cout << "|" << left << setw(15) << clint.Phone_Number;
    cout << "|" << left << setw(10) << clint.Acount_Balnce << '\n';
}
void Print_Data_File(vector<sClints> vClints)
{
    cout << "\t\t\t\t The List of [" << vClints.size() << "]clint" << endl;
    cout << "____________________________________________________________________________________________\n";
    cout << "|" << left << setw(15) << "Acount Number";
    cout << "|" << left << setw(10) << "PIN Code";
    cout << "|" << left << setw(30) << "Clint Name";
    cout << "|" << left << setw(15) << "Phone";
    cout << "|" << left << setw(10) << "Balnce" << endl;
    cout << "___________________________________________________________________________________________" << endl;
    for (sClints clint : vClints)
    {
        Print_Record(clint);
    }
    cout << "___________________________________________________________________________________________" << endl;
}
enMainMenueScreen Reade_Choise()
{
    short choise;
    cout << "Choose What Do you Want to do ? [1 to 7] ?  ";
    cin >> choise;
    return static_cast<enMainMenueScreen>(choise);
}
enMainMenueScreen Main_Menue_Screen()
{
    cout << "==============================================\n";
    cout << "\t\tMain Menue Screen\n";
    cout << "==============================================\n";
    cout << "\t[1] Show Clint List.\n";
    cout << "\t[2] Add New Clint.\n";
    cout << "\t[3] Delet Clint.\n";
    cout << "\t[4] Update Clint Info.\n";
    cout << "\t[5] Finde Clint.\n";
    cout << "\t[6] Transctions.\n";
    cout << "\t[7] Exit.\n";
    cout << "==============================================\n";
    return Reade_Choise();
}
void Show_Clint(vector<sClints> vClints)
{
    system("cls");
    Print_Data_File(vClints);
}
void Get_Back()
{
    cout << "Enter Any key to get back main screen  ";
    system("pause>0");
    system("cls");
}
bool Find_Clint_By_AcountNumber(string AcountNumber, vector<sClints> vclint, sClints &clint)
{
    for (sClints C : vclint)
    {
        if (C.Acount_Number == AcountNumber)
        {
            clint = C;
            return true;
        }
    }
    return false;
}
sClints Read_Info(vector<sClints> vclints)
{
    sClints clint;
    sClints f;
    bool Is_Found = false;
    do
    {
        cout << "Enter The Acount Number ";
        cin >> clint.Acount_Number;
        if (Find_Clint_By_AcountNumber(clint.Acount_Number, vclints, f))
        {
            Is_Found = true;
            cout << "You can not use this acount Number ";
        }
        else
        {
            Is_Found = false;
        }

    } while (Is_Found);

    cout << "Enter The PIN Code ";
    cin >> clint.PIN_Code;

    cout << "Enter The Clint Name ";
    getline(cin >> ws, clint.Clint_Name);

    cout << "Enter The Phone Number ";
    cin >> clint.Phone_Number;

    cout << "Enter The Acount Balnce ";
    cin >> clint.Acount_Balnce;

    return clint;
}
string Convert_Record_To_Line(sClints clint, string Suprater = "  ")
{
    string Line = "";
    Line += clint.Acount_Number + Suprater;
    Line += clint.PIN_Code + Suprater;
    Line += clint.Clint_Name + Suprater;
    Line += clint.Phone_Number + Suprater;
    Line += clint.Acount_Balnce;

    return Line;
}
void Add_New_Clint(string File_Name, vector<sClints> &vClints)
{
    fstream MyFile;
    MyFile.open(File_Name, ios ::out | ios ::app);
    sClints New_Clint;
    string Line;
    char ch = 'n';
    do
    {
        system("cls");
        cout << "\tAdding New Clint \n\n";
        New_Clint = Read_Info(vClints); // Read the new info about new clint
        if (New_Clint.Acount_Number == "")
        {
            return;
        }
        Line = Convert_Record_To_Line(New_Clint);
        if (MyFile.is_open())
        {
            MyFile << Line << endl;
            cout << "The Clint Added Successfully \n\n";
        }
        vClints = Load_Data_From_File(FILE_NAME);
        cout << "do you want to add more clints [Y/N]  ";
        cin >> ch;
    } while (toupper(ch) == 'Y');
    MyFile.close();
}
string ReadAcountNumber()
{
    string Number;
    cout << "Enter the Acount Number ";
    cin >> Number;
    return Number;
}
void Print_Card_Clint(sClints clint)
{
    cout << "\t\t Clint Card \n";
    cout << "___________________________________________________________\n";
    cout << "Acount Number   :" << clint.Acount_Number << endl;
    cout << "PIN Code        :" << clint.PIN_Code << endl;
    cout << "Clint Name      :" << clint.Clint_Name << endl;
    cout << "Phone Number    :" << clint.Phone_Number << endl;
    cout << "Acount Balnce   :" << clint.Acount_Balnce << endl;
    cout << "___________________________________________________________\n";
}
bool Mark_For_Delet(string AcountNumber, vector<sClints> &vclint)
{
    for (sClints &C : vclint)
    {
        if (C.Acount_Number == AcountNumber)
        {
            C.MarkForDelet = true;
            return 1;
        }
    }
    return false;
}
vector<sClints> Save_Vector_To_File(string FileName, vector<sClints> vclint)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string Line;
    if (MyFile.is_open())
    {
        for (sClints C : vclint)
        {
            if (C.MarkForDelet == false)
            {
                Line = Convert_Record_To_Line(C);
                MyFile << Line << endl;
            }
        }
        MyFile.close();
    }
    return vclint;
}
bool Delet_Clint_By_AcountNumber(vector<sClints> &vClints)
{
    system("cls");
    cout << "_______________________________________________\n";
    cout << "\t\tDele Clint\n";
    cout << "_______________________________________________\n";
    char ch = 'n';
    sClints clint;
    string AcountNumber = ReadAcountNumber();
    if (Find_Clint_By_AcountNumber(AcountNumber, vClints, clint))
    {
        Print_Card_Clint(clint);
        cout << " Do You Want to Delet This Clint [Y]YES  /[N]-NO :  ";
        cin >> ch;
        if (toupper(ch) == 'Y')
        {
            Mark_For_Delet(AcountNumber, vClints);
            Save_Vector_To_File(FILE_NAME, vClints);
            vClints = Load_Data_From_File(FILE_NAME);
        }
        cout << "The clint deleted Successfully\n";
        return 1;
    }
    else
        cout << "Clint with " << AcountNumber << " Acount Number is not founde \n";
    return 0;
}
bool UpDate_Clint(string AcountNumber, vector<sClints> &vclint, sClints clint)
{
    for (sClints &C : vclint)
    {
        if (C.Acount_Number == AcountNumber)
        {
            C = clint;
            return true;
        }
    }
    return false;
}
sClints New_Info(string AcountNumber)
{
    sClints info;
    info.Acount_Number = AcountNumber;
    cout << "Enter The PIN Code :";
    cin >> info.PIN_Code;

    cout << "Enter Clint Name   :";
    getline(cin >> ws, info.Clint_Name);

    cout << "Enter Phone Number :";
    cin >> info.Phone_Number;

    cout << "Enter Acount Balnce:";
    cin >> info.Acount_Balnce;

    return info;
}
void Updata_Clint_Information(vector<sClints> &vClints)
{
    system("cls");
    cout << "_______________________________________________\n";
    cout << "\t\t Update Clint\n";
    cout << "_______________________________________________\n";

    string AcountNumber = ReadAcountNumber();
    sClints clint;
    if (Find_Clint_By_AcountNumber(AcountNumber, vClints, clint))
    {
        Print_Card_Clint(clint);
        sClints clint = New_Info(AcountNumber);
        UpDate_Clint(AcountNumber, vClints, clint);
        Save_Vector_To_File(FILE_NAME, vClints);
        vClints = Load_Data_From_File(FILE_NAME);
    }
    else
    {
        cout << "The Acount Number " << AcountNumber << " is not found \n";
    }
}
void Print_Clint_By_AcountNumber(vector<sClints> vclint)
{
    system("cls");
    string AcountNumber = ReadAcountNumber();
    sClints clint;
    if (Find_Clint_By_AcountNumber(AcountNumber, vclint, clint))
    {
        cout << "_______________________________________________\n";
        Print_Card_Clint(clint);
        cout << "_______________________________________________\n";
    }
    else
    {
        cout << "The Acount Number " << AcountNumber << " is not found \n";
    }
}
string ReadAcountNumber2(vector<sClints> vclints, sClints &clint)
{
    string Number;
    cout << "Enter the Acount Number ";
    cin >> Number;
    while (!Find_Clint_By_AcountNumber(Number, vclints, clint))
    {
        cout << "The Acount Number [" << Number << "] is not foind enter anther one \n";
        cin >> Number;
    }
    return Number;
}
int Take_Deposit()
{
    int depoist;
    cout << "Please Enter How mach you want to add  :";
    cin >> depoist;
    return depoist;
}
void Depoist_Clint_Acount_Balnce(vector<sClints> &vClints)
{
    string AcountNumber = ReadAcountNumber();
    sClints clint;
    if (Find_Clint_By_AcountNumber(AcountNumber, vClints, clint))
    {
        sClints clint = New_Info(AcountNumber);
        UpDate_Clint(AcountNumber, vClints, clint);
        Save_Vector_To_File(FILE_NAME, vClints);
        vClints = Load_Data_From_File(FILE_NAME);
    }
    else
    {
        cout << "The Acount Number " << AcountNumber << " is not found \n";
    }
}
bool Depoist_Clint(string AcountNumber, vector<sClints> &vclint, int Mnay)
{
    for (sClints &C : vclint)
    {
        if (C.Acount_Number == AcountNumber)
        {
            Mnay += stoi(C.Acount_Balnce);
            string sMany = to_string(Mnay);
            C.Acount_Balnce = sMany;
            return true;
        }
    }
    return false;
}
vector<sClints> Add_Depoist_To_File_And_Vector(string FileName, vector<sClints> &vclint, string AcountNumber, int depoist)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string Line;
    if (MyFile.is_open())
    {
        for (sClints &C : vclint)
        {
            Depoist_Clint(AcountNumber, vclint, depoist);
            Line = Convert_Record_To_Line(C);
            MyFile << Line << endl;
        }
        MyFile.close();
    }
    return vclint;
}
void Show_Deposit(vector<sClints> &vClint)
{
    sClints clint;
    int depoist = 0;
    char Answer;
    cout << "--------------------------------------\n";
    cout << "\t\t Deposit\n";
    cout << "--------------------------------------\n";
    string AcountNumber = ReadAcountNumber2(vClint, clint); // ياخذ الرقم ويتحقق منه
    Print_Card_Clint(clint);                                // يطبع العميل
    depoist = Take_Deposit();
    cout << "Are sure to depoist " << depoist << " to Acount Number " << AcountNumber;
    cin >> Answer;
    if (toupper(Answer) == 'Y')
    {
        Add_Depoist_To_File_And_Vector(FILE_NAME, vClint, AcountNumber, depoist);
        vClint = Load_Data_From_File(FILE_NAME);
    }
    else
    {
        return;
    }
}
int Take_WithDrow(sClints clint)
{
    int many;
    cout << "Please Enter WithDrow Amount  :";
    cin >> many;
    while (many > stoi(clint.Acount_Balnce))
    {
        cout << "You can not withdrow this from your Acount Balnce you Juit have " << clint.Acount_Balnce;
        cout << "\n\nPlease Enter WithDrow Amount  :";
        cin >> many;
    }
    return many;
}
bool WithDrow_Clint(string AcountNumber, vector<sClints> &vclint, int Mnay)
{
    for (sClints &C : vclint)
    { // 10,000                        10,000-15,000=-5,000
        if (C.Acount_Number == AcountNumber)
        {
            string sMany;
            sMany = to_string(stoi(C.Acount_Balnce) - Mnay);
            C.Acount_Balnce = sMany;
            return true;
        }
    }
    return false;
}
vector<sClints> Add_WithDrow_To_File_And_Vector(string FileName, vector<sClints> &vclint, string AcountNumber, int WithDrow)
{
    fstream MyFile;
    MyFile.open(FileName, ios::out);
    string Line;
    if (MyFile.is_open())
    {
        for (sClints &C : vclint)
        {
            WithDrow_Clint(AcountNumber, vclint, WithDrow);
            Line = Convert_Record_To_Line(C);
            MyFile << Line << endl;
        }
        MyFile.close();
    }
    return vclint;
}
void Show_WithDeow(vector<sClints> &vClints)
{
    string AcountNumber;
    sClints clint;
    int WithDrow;
    AcountNumber = ReadAcountNumber2(vClints, clint);
    Print_Card_Clint(clint);
    WithDrow = Take_WithDrow(clint);
    // WithDrow_Clint(AcountNumber,vClints,WithDrow);
    Add_WithDrow_To_File_And_Vector(FILE_NAME, vClints, AcountNumber, WithDrow);
    vClints = Load_Data_From_File(FILE_NAME);
}
int Total_Acount_Balnce(vector<sClints> vClints)
{
    int Total = 0;
    for (sClints C : vClints)
    {

        Total += stoi(C.Acount_Balnce);
    }
    return Total;
}
void Show_Total_Acount_Balnce(vector<sClints> vClints)
{
    Show_Clint(vClints);
    cout << "\n\n \t\t\t  Total Acount Balnce = ";
    cout << Total_Acount_Balnce(vClints) << endl;
}
void TransactionsMenuScreen(vector<sClints> &vClints);
void PerfromTranscationMenueOption(enTrancsactions optional, vector<sClints> &vClints)
{
    switch (optional)
    {
    case enTrancsactions::DEPOSIT:
    {
        Show_Deposit(vClints);
    }
    break;

    case enTrancsactions::WHITHDROW:
    {
        Show_WithDeow(vClints);
    }
    break;

    case enTrancsactions::TOTAL_BALNCE:
    {
        Show_Total_Acount_Balnce(vClints);
    }
    break;
    case enTrancsactions::MAIN_MENUE:
    {
        system("cls");
        Main_Menue_Screen();
    }
    break;

    default:
    {
        cout << "Enter Right Choise \n";
    }
    }
    Get_Back();
    TransactionsMenuScreen(vClints);
}
enTrancsactions Read_Choise()
{
    short choise;
    cout << "Enter Your Choise [1-4]   ";
    cin >> choise;
    return static_cast<enTrancsactions>(choise);
}
void TransactionsMenuScreen(vector<sClints> &vClints)
{
    system("cls");
    cout << "=========================================================\n";
    cout << "\t\tTransactions Menu Screen\n";
    cout << "=========================================================\n";
    cout << "\t[1] Deposit.\n";
    cout << "\t[2] Whithdraw.\n";
    cout << "\t[3] Total Balnce.\n";
    cout << "\t[4] Main Menue.\n";
    cout << "=========================================================\n";
    PerfromTranscationMenueOption(Read_Choise(), vClints);
}
int main()
{
    vector<sClints> vClints;
    vClints = Load_Data_From_File(FILE_NAME);
    bool Exit = false;
    while (!Exit)
    {
        enMainMenueScreen choise = Main_Menue_Screen();
        switch (choise)
        {
        case enMainMenueScreen::ShowClint:
        {
            Show_Clint(vClints);
            Get_Back();
        }
        break;

        case enMainMenueScreen::Add_Clint:
        {
            Add_New_Clint(FILE_NAME, vClints);
            Get_Back();
        }
        break;

        case enMainMenueScreen ::Delet_Clint:
        {
            Delet_Clint_By_AcountNumber(vClints);
            Get_Back();
        }
        break;
        case enMainMenueScreen::Update_Clint:
        {
            Updata_Clint_Information(vClints);
            Get_Back();
        }
        break;
        case enMainMenueScreen::Find_Clint:
        {
            Print_Clint_By_AcountNumber(vClints);
            Get_Back();
        }
        break;
        case enMainMenueScreen::Transaction:
        {
            system("cls");
            TransactionsMenuScreen(vClints);
            Get_Back();
        }
        break;
        case enMainMenueScreen::Exit:
        {
            cout << "Thanks for using our application^_^";
            exit(0);     //  هذه داله جاهزه تخرجك من اي مكان من البرنامج
            Exit = true; // نفس الشيء بس داله من صنعك انت
        }
        break;

        default:
        {
            cout << "Enter Right Choise Please";
            Get_Back();
        }
        }
    }
    return 0;
}