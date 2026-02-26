// client.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <windows.h>
#include <iostream>
#include <conio.h>
using namespace std;

int main()
{
    setlocale(0, "rus");
    HANDLE hPrinterMutex = OpenMutex(SYNCHRONIZE, FALSE, L"PrinterMutex");
    if (!hPrinterMutex)
    {
        cout << "Принтер не найден" << endl;
        return GetLastError();
    }

    DWORD priority = GetPriorityClass(GetCurrentProcess());
    cout << "Клиент" << endl;
    cout << "Приоритет: ";
    if (priority == IDLE_PRIORITY_CLASS)
        cout << "фоновый";
    else if (priority == NORMAL_PRIORITY_CLASS)
        cout << "нормальный";
    else if (priority == HIGH_PRIORITY_CLASS)
        cout << "высокий";
    cout << endl;
    cout << "Нажмите на p для печати" << endl;
    cout << "Нажмите x для выхода\n" << endl;
    char key;

    while (true)
    {
        key = _getch();
        if (key == 'x' || key == 'X')
        {
            cout << "Пака" << endl;
            break;
        }
        else if (key == 'p' || key == 'P') {
            cout << "\nОтправка на печать..." << endl;
            WaitForSingleObject(hPrinterMutex, INFINITE);
            Sleep(1000);
            cout << "Отправлено" << endl;
            Sleep(5000);
            cout << "Ожидание печати..." << endl;
            ReleaseMutex(hPrinterMutex);
            Sleep(1000);
            WaitForSingleObject(hPrinterMutex, INFINITE);
            cout << "Печать завершена" << endl;
            ReleaseMutex(hPrinterMutex);
            Sleep(1000);
            cout << endl;
        }
    }
    CloseHandle(hPrinterMutex);
    return 0;
}