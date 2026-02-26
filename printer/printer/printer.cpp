// printer.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <Windows.h>
#include <conio.h>
using namespace std;

void LoadClients(wchar_t* clientPath, int count)
{
    for (int i = 0; i < count; i++)
    {
        int randomPrior = 1 + rand() % 3;
        STARTUPINFO si;
        PROCESS_INFORMATION pi;
        ZeroMemory(&si, sizeof(si));
        si.cb = sizeof(si);
        if (!CreateProcess(clientPath, NULL, NULL, NULL, FALSE, CREATE_NEW_CONSOLE, NULL, NULL, &si, &pi))
        {
            cout << "Ошибка запуска клиента " << i + 1 << ": " << GetLastError() << endl;
            continue;
        }

        if (randomPrior == 1)
            SetPriorityClass(pi.hProcess, IDLE_PRIORITY_CLASS);
        else if (randomPrior == 2)
            SetPriorityClass(pi.hProcess, NORMAL_PRIORITY_CLASS);
        else
            SetPriorityClass(pi.hProcess, HIGH_PRIORITY_CLASS);

        cout << "Клиент " << i + 1 << ": " << (randomPrior == 1 ? "фоновый" : (randomPrior == 2 ? "нормальный" : "высокий")) << endl;
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

int main()
{
    setlocale(0, "rus");
    wchar_t clientPath[] = L"D:\\система прогр\\pract12\\client\\x64\\Debug\\client.exe";
    HANDLE hPrinterMutex = CreateMutex(NULL, FALSE, L"PrinterMutex");
    DWORD waitResult = WaitForSingleObject(hPrinterMutex, 100);
    bool running = true;
    bool afterPrint = false;

    if (!hPrinterMutex)
    {
        cout << "Ошибка создания мьютекса: " << GetLastError() << endl;
        return 1;
    }

    cout << "p - запустить клиентов, x - выход" << endl;
    cout << "\nСостояние - готов" << endl;

    while (running)
    {
        if (_kbhit())
        {
            char key = _getch();
            if (key == 'p' || key == 'P')
            {
                cout << "Количество клиентов: ";
                int count;
                cin >> count;
                LoadClients(clientPath, count);
                cout << "Состояние - готов\n" << endl;
            }
            else if (key == 'x' || key == 'X')
            {
                cout << "\nВыключение" << endl;
                running = false;
                break;
            }
        }

        if (afterPrint)
        {
            cout << "\nНажмите p для запуска клиентов" << endl;
            for (int i = 5; i > 0 && afterPrint; i--)
            {
                for (int j = 0; j < 10; j++)
                {
                    Sleep(100);
                    if (_kbhit())
                    {
                        char key = _getch();
                        if (key == 'p' || key == 'P')
                        {
                            cout << "Количество клиентов: ";
                            int count;
                            cin >> count;
                            LoadClients(clientPath, count);
                            cout << "\nСостояние - готов" << endl;
                            afterPrint = false;
                            break;
                        }
                        else if (key == 'x' || key == 'X')
                        {
                            cout << "\nВыключение" << endl;
                            running = false;
                            afterPrint = false;
                            break;
                        }
                    }
                }
                if (!afterPrint || !running) break;
            }
            afterPrint = false;
        }

        if (waitResult == WAIT_OBJECT_0 && running)
        {
            int printTime = 5 + rand() % 11;
            for (int sec = 0; sec < printTime&& running; sec++)
            {
                Sleep(1000);
                if (_kbhit())
                {
                    char key = _getch();
                    if (key == 'x' || key == 'X')
                    {
                        cout << "\nПечать прервана" << endl;
                        ReleaseMutex(hPrinterMutex);
                        running = false;
                        break;
                    }
                }
            }

            if (running)
            {
                cout << (printTime > 10 ? "Ошибка печати" : "Печать завершена") << endl;
                ReleaseMutex(hPrinterMutex);
                cout << "Состояние - готов" << endl;
                afterPrint = true;
            }
        }
    }

    CloseHandle(hPrinterMutex);
    cout << "Принтер выключен" << endl;
    return 0;
}