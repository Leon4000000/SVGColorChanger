#include "SVGColorChanger.h"
#include <windows.h>
#include <iostream>
#include <d2d1_3.h>
#include <wincodec.h>
#include <shlwapi.h>
#include <vcclr.h>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "shlwapi.lib")

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::SetCompatibleTextRenderingDefault(false);
    Application::EnableVisualStyles();
    SVGColorChanger::SVGColorChanger form;
    Application::Run(% form);
}
