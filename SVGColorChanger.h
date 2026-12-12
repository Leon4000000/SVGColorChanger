#include "Saturation.h"
#include "Sepia.h"
#include "Bright.h"
#include <windows.h>
#include <string.h>
#include <d2d1_3.h>
#include <wincodec.h>
#include <shlwapi.h>
#include <vcclr.h>
#include <cmath>

#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "shlwapi.lib")
#pragma once

namespace SVGColorChanger {

	using namespace System;
	using namespace System::Text;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::IO;
	using namespace System::Collections::Generic;

	/// <summary>
	/// Сводка для SVGColorChanger
	/// </summary>
	public ref class SVGColorChanger : public System::Windows::Forms::Form
	{
	public:
		SVGColorChanger(void)
		{
			InitializeComponent();
			//
			//TODO: добавьте код конструктора
			//
		}

	protected:
		/// <summary>
		/// Освободить все используемые ресурсы.
		/// </summary>
		~SVGColorChanger()
		{
			if (components)
			{
				delete components;
			}
		}
	protected:
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Button^ button3;
	private: System::Windows::Forms::Button^ button2;
	private: System::Windows::Forms::Button^ button1;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::GroupBox^ ControlGroup;
	private: System::Windows::Forms::GroupBox^ ComingSoon;
	private: System::Windows::Forms::GroupBox^ ImageGroup;
	private: System::Windows::Forms::GroupBox^ ColorGroup;
	private: System::Windows::Forms::GroupBox^ Color1;
	private: System::Windows::Forms::Button^ ColorButton1;
	private: System::Windows::Forms::Label^ labelColor2_4;
	private: System::Windows::Forms::NumericUpDown^ ALPHA;
	private: System::Windows::Forms::Label^ labelColor2_1;
	private: System::Windows::Forms::ListBox^ listBox1;
	private: System::Windows::Forms::NumericUpDown^ GREEN;
	private: System::Windows::Forms::Label^ labelColor2_2;
	private: System::Windows::Forms::NumericUpDown^ BLUE;
	private: System::Windows::Forms::Label^ labelColor2_3;
	private: System::Windows::Forms::NumericUpDown^ RED;
	private: System::Windows::Forms::ListBox^ listBox2;
	private: bool up = false;
	private: bool svgRendered = false;
	private: float vbX = 0.0f, vbY = 0.0f, scale = 1.0f, offsetX = 0.0f, offsetY = 0.0f, svgW = 0.0f, svgH = 0.0f, l = 0.0f;
	private: int c1 = 0, c2 = 0, c3 = 0;
	private: String^ rawSvg;
	private: UINT canvasSize = 1024;
	private: Bitmap^ fullBmp = nullptr;
	private: HRESULT hr;
	private: System::Collections::Generic::List<String^>^ OG0 = gcnew List<String^>();
	private: System::Collections::Generic::List<String^>^ OG1 = gcnew List<String^>();
	private: System::Collections::Generic::List<String^>^ OG2 = gcnew List<String^>();
	private: static initonly String^ baseDir = AppDomain::CurrentDomain->BaseDirectory;
	private: System::Windows::Forms::Button^ button4;
	private: System::Windows::Forms::Button^ button5;
	private: System::Windows::Forms::Button^ button7;
	private: System::Windows::Forms::Button^ button6;
	private:
		/// <summary>
		/// Обязательная переменная конструктора.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Требуемый метод для поддержки конструктора — не изменяйте 
		/// содержимое этого метода с помощью редактора кода.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(SVGColorChanger::typeid));
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->button3 = (gcnew System::Windows::Forms::Button());
			this->button2 = (gcnew System::Windows::Forms::Button());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->ControlGroup = (gcnew System::Windows::Forms::GroupBox());
			this->ComingSoon = (gcnew System::Windows::Forms::GroupBox());
			this->button7 = (gcnew System::Windows::Forms::Button());
			this->button6 = (gcnew System::Windows::Forms::Button());
			this->button5 = (gcnew System::Windows::Forms::Button());
			this->button4 = (gcnew System::Windows::Forms::Button());
			this->ImageGroup = (gcnew System::Windows::Forms::GroupBox());
			this->ColorGroup = (gcnew System::Windows::Forms::GroupBox());
			this->listBox2 = (gcnew System::Windows::Forms::ListBox());
			this->listBox1 = (gcnew System::Windows::Forms::ListBox());
			this->Color1 = (gcnew System::Windows::Forms::GroupBox());
			this->GREEN = (gcnew System::Windows::Forms::NumericUpDown());
			this->labelColor2_2 = (gcnew System::Windows::Forms::Label());
			this->BLUE = (gcnew System::Windows::Forms::NumericUpDown());
			this->labelColor2_3 = (gcnew System::Windows::Forms::Label());
			this->RED = (gcnew System::Windows::Forms::NumericUpDown());
			this->labelColor2_1 = (gcnew System::Windows::Forms::Label());
			this->ALPHA = (gcnew System::Windows::Forms::NumericUpDown());
			this->labelColor2_4 = (gcnew System::Windows::Forms::Label());
			this->ColorButton1 = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->ControlGroup->SuspendLayout();
			this->ComingSoon->SuspendLayout();
			this->ImageGroup->SuspendLayout();
			this->ColorGroup->SuspendLayout();
			this->Color1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->GREEN))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BLUE))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->RED))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ALPHA))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->pictureBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->pictureBox1->Location = System::Drawing::Point(0, 18);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(360, 401);
			this->pictureBox1->TabIndex = 4;
			this->pictureBox1->TabStop = false;
			// 
			// button3
			// 
			this->button3->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->button3->Enabled = false;
			this->button3->Location = System::Drawing::Point(279, 10);
			this->button3->Name = L"button3";
			this->button3->Size = System::Drawing::Size(75, 23);
			this->button3->TabIndex = 2;
			this->button3->Text = L"Сохранить";
			this->button3->UseVisualStyleBackColor = true;
			this->button3->Click += gcnew System::EventHandler(this, &SVGColorChanger::button3_Click);
			// 
			// button2
			// 
			this->button2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->button2->Location = System::Drawing::Point(198, 10);
			this->button2->Name = L"button2";
			this->button2->Size = System::Drawing::Size(75, 23);
			this->button2->TabIndex = 1;
			this->button2->Text = L"Загрузить";
			this->button2->UseVisualStyleBackColor = true;
			this->button2->Click += gcnew System::EventHandler(this, &SVGColorChanger::button2_Click);
			// 
			// button1
			// 
			this->button1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->button1->AutoSizeMode = System::Windows::Forms::AutoSizeMode::GrowAndShrink;
			this->button1->Enabled = false;
			this->button1->Location = System::Drawing::Point(117, 10);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(75, 23);
			this->button1->TabIndex = 0;
			this->button1->Text = L"Сбросить";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &SVGColorChanger::button1_Click);
			// 
			// label1
			// 
			this->label1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right));
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(6, 15);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(86, 13);
			this->label1->TabIndex = 7;
			this->label1->Text = L"От SC-B4 (2026)";
			// 
			// ControlGroup
			// 
			this->ControlGroup->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->ControlGroup->Controls->Add(this->button3);
			this->ControlGroup->Controls->Add(this->button1);
			this->ControlGroup->Controls->Add(this->label1);
			this->ControlGroup->Controls->Add(this->button2);
			this->ControlGroup->Location = System::Drawing::Point(268, 435);
			this->ControlGroup->Name = L"ControlGroup";
			this->ControlGroup->Size = System::Drawing::Size(360, 36);
			this->ControlGroup->TabIndex = 15;
			this->ControlGroup->TabStop = false;
			// 
			// ComingSoon
			// 
			this->ComingSoon->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left));
			this->ComingSoon->Controls->Add(this->button7);
			this->ComingSoon->Controls->Add(this->button6);
			this->ComingSoon->Controls->Add(this->button5);
			this->ComingSoon->Controls->Add(this->button4);
			this->ComingSoon->Location = System::Drawing::Point(9, 435);
			this->ComingSoon->Name = L"ComingSoon";
			this->ComingSoon->Size = System::Drawing::Size(253, 36);
			this->ComingSoon->TabIndex = 16;
			this->ComingSoon->TabStop = false;
			// 
			// button7
			// 
			this->button7->Enabled = false;
			this->button7->Location = System::Drawing::Point(188, 10);
			this->button7->Name = L"button7";
			this->button7->Size = System::Drawing::Size(60, 23);
			this->button7->TabIndex = 22;
			this->button7->Text = L"Яркость";
			this->button7->UseVisualStyleBackColor = true;
			this->button7->Click += gcnew System::EventHandler(this, &SVGColorChanger::button7_Click);
			// 
			// button6
			// 
			this->button6->Enabled = false;
			this->button6->Location = System::Drawing::Point(114, 10);
			this->button6->Name = L"button6";
			this->button6->Size = System::Drawing::Size(68, 23);
			this->button6->TabIndex = 21;
			this->button6->Text = L"Насыщен";
			this->button6->UseVisualStyleBackColor = true;
			this->button6->Click += gcnew System::EventHandler(this, &SVGColorChanger::button6_Click);
			// 
			// button5
			// 
			this->button5->Enabled = false;
			this->button5->Location = System::Drawing::Point(60, 10);
			this->button5->Name = L"button5";
			this->button5->Size = System::Drawing::Size(48, 23);
			this->button5->TabIndex = 20;
			this->button5->Text = L"Сепия";
			this->button5->UseVisualStyleBackColor = true;
			this->button5->Click += gcnew System::EventHandler(this, &SVGColorChanger::button5_Click);
			// 
			// button4
			// 
			this->button4->Enabled = false;
			this->button4->Location = System::Drawing::Point(6, 10);
			this->button4->Name = L"button4";
			this->button4->Size = System::Drawing::Size(48, 23);
			this->button4->TabIndex = 19;
			this->button4->Text = L"Ч/Б";
			this->button4->UseVisualStyleBackColor = true;
			this->button4->Click += gcnew System::EventHandler(this, &SVGColorChanger::button4_Click);
			// 
			// ImageGroup
			// 
			this->ImageGroup->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->ImageGroup->Controls->Add(this->pictureBox1);
			this->ImageGroup->Location = System::Drawing::Point(268, 9);
			this->ImageGroup->Name = L"ImageGroup";
			this->ImageGroup->Size = System::Drawing::Size(360, 420);
			this->ImageGroup->TabIndex = 17;
			this->ImageGroup->TabStop = false;
			this->ImageGroup->Text = L"Предварительный просмотр (Здесь ничего нет)";
			// 
			// ColorGroup
			// 
			this->ColorGroup->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->ColorGroup->Controls->Add(this->listBox2);
			this->ColorGroup->Controls->Add(this->listBox1);
			this->ColorGroup->Controls->Add(this->Color1);
			this->ColorGroup->Location = System::Drawing::Point(9, 9);
			this->ColorGroup->Name = L"ColorGroup";
			this->ColorGroup->Size = System::Drawing::Size(253, 420);
			this->ColorGroup->TabIndex = 18;
			this->ColorGroup->TabStop = false;
			this->ColorGroup->Text = L"Цвета";
			// 
			// listBox2
			// 
			this->listBox2->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->listBox2->FormattingEnabled = true;
			this->listBox2->Location = System::Drawing::Point(130, 85);
			this->listBox2->Name = L"listBox2";
			this->listBox2->Size = System::Drawing::Size(118, 329);
			this->listBox2->TabIndex = 21;
			this->listBox2->SelectedIndexChanged += gcnew System::EventHandler(this, &SVGColorChanger::listBox2_SelectedIndexChanged);
			// 
			// listBox1
			// 
			this->listBox1->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->listBox1->FormattingEnabled = true;
			this->listBox1->Location = System::Drawing::Point(6, 85);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(118, 329);
			this->listBox1->TabIndex = 20;
			this->listBox1->SelectedIndexChanged += gcnew System::EventHandler(this, &SVGColorChanger::listBox1_SelectedIndexChanged);
			// 
			// Color1
			// 
			this->Color1->Controls->Add(this->GREEN);
			this->Color1->Controls->Add(this->labelColor2_2);
			this->Color1->Controls->Add(this->BLUE);
			this->Color1->Controls->Add(this->labelColor2_3);
			this->Color1->Controls->Add(this->RED);
			this->Color1->Controls->Add(this->labelColor2_1);
			this->Color1->Controls->Add(this->ALPHA);
			this->Color1->Controls->Add(this->labelColor2_4);
			this->Color1->Controls->Add(this->ColorButton1);
			this->Color1->Location = System::Drawing::Point(6, 16);
			this->Color1->Name = L"Color1";
			this->Color1->Size = System::Drawing::Size(242, 64);
			this->Color1->TabIndex = 19;
			this->Color1->TabStop = false;
			this->Color1->Text = L"Color";
			// 
			// GREEN
			// 
			this->GREEN->Enabled = false;
			this->GREEN->Location = System::Drawing::Point(129, 16);
			this->GREEN->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->GREEN->Name = L"GREEN";
			this->GREEN->Size = System::Drawing::Size(38, 20);
			this->GREEN->TabIndex = 34;
			this->GREEN->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->GREEN->ValueChanged += gcnew System::EventHandler(this, &SVGColorChanger::Color_ValueChanged);
			// 
			// labelColor2_2
			// 
			this->labelColor2_2->AutoSize = true;
			this->labelColor2_2->Location = System::Drawing::Point(105, 19);
			this->labelColor2_2->Name = L"labelColor2_2";
			this->labelColor2_2->Size = System::Drawing::Size(18, 13);
			this->labelColor2_2->TabIndex = 33;
			this->labelColor2_2->Text = L"G:";
			// 
			// BLUE
			// 
			this->BLUE->Enabled = false;
			this->BLUE->Location = System::Drawing::Point(196, 16);
			this->BLUE->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->BLUE->Name = L"BLUE";
			this->BLUE->Size = System::Drawing::Size(38, 20);
			this->BLUE->TabIndex = 32;
			this->BLUE->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->BLUE->ValueChanged += gcnew System::EventHandler(this, &SVGColorChanger::Color_ValueChanged);
			// 
			// labelColor2_3
			// 
			this->labelColor2_3->AutoSize = true;
			this->labelColor2_3->Location = System::Drawing::Point(173, 19);
			this->labelColor2_3->Name = L"labelColor2_3";
			this->labelColor2_3->Size = System::Drawing::Size(17, 13);
			this->labelColor2_3->TabIndex = 31;
			this->labelColor2_3->Text = L"B:";
			// 
			// RED
			// 
			this->RED->Enabled = false;
			this->RED->Location = System::Drawing::Point(61, 16);
			this->RED->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->RED->Name = L"RED";
			this->RED->Size = System::Drawing::Size(38, 20);
			this->RED->TabIndex = 30;
			this->RED->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 255, 0, 0, 0 });
			this->RED->ValueChanged += gcnew System::EventHandler(this, &SVGColorChanger::Color_ValueChanged);
			// 
			// labelColor2_1
			// 
			this->labelColor2_1->AutoSize = true;
			this->labelColor2_1->Location = System::Drawing::Point(38, 19);
			this->labelColor2_1->Name = L"labelColor2_1";
			this->labelColor2_1->Size = System::Drawing::Size(18, 13);
			this->labelColor2_1->TabIndex = 28;
			this->labelColor2_1->Text = L"R:";
			// 
			// ALPHA
			// 
			this->ALPHA->DecimalPlaces = 5;
			this->ALPHA->Enabled = false;
			this->ALPHA->Increment = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 327680 });
			this->ALPHA->Location = System::Drawing::Point(61, 38);
			this->ALPHA->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->ALPHA->Name = L"ALPHA";
			this->ALPHA->Size = System::Drawing::Size(173, 20);
			this->ALPHA->TabIndex = 27;
			this->ALPHA->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->ALPHA->ValueChanged += gcnew System::EventHandler(this, &SVGColorChanger::ALPHA_ValueChanged);
			// 
			// labelColor2_4
			// 
			this->labelColor2_4->AutoSize = true;
			this->labelColor2_4->Location = System::Drawing::Point(38, 41);
			this->labelColor2_4->Name = L"labelColor2_4";
			this->labelColor2_4->Size = System::Drawing::Size(17, 13);
			this->labelColor2_4->TabIndex = 26;
			this->labelColor2_4->Text = L"A:";
			// 
			// ColorButton1
			// 
			this->ColorButton1->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(255)),
				static_cast<System::Int32>(static_cast<System::Byte>(255)));
			this->ColorButton1->Enabled = false;
			this->ColorButton1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->ColorButton1->Location = System::Drawing::Point(7, 20);
			this->ColorButton1->Name = L"ColorButton1";
			this->ColorButton1->Size = System::Drawing::Size(25, 25);
			this->ColorButton1->TabIndex = 0;
			this->ColorButton1->UseVisualStyleBackColor = false;
			this->ColorButton1->Click += gcnew System::EventHandler(this, &SVGColorChanger::ColorButton1_Click);
			// 
			// SVGColorChanger
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(640, 480);
			this->Controls->Add(this->ComingSoon);
			this->Controls->Add(this->ControlGroup);
			this->Controls->Add(this->ImageGroup);
			this->Controls->Add(this->ColorGroup);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MinimumSize = System::Drawing::Size(656, 480);
			this->Name = L"SVGColorChanger";
			this->Text = L"SVGColorChanger";
			this->Load += gcnew System::EventHandler(this, &SVGColorChanger::SVGColorChanger_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ControlGroup->ResumeLayout(false);
			this->ControlGroup->PerformLayout();
			this->ComingSoon->ResumeLayout(false);
			this->ImageGroup->ResumeLayout(false);
			this->ColorGroup->ResumeLayout(false);
			this->Color1->ResumeLayout(false);
			this->Color1->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->GREEN))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->BLUE))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->RED))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ALPHA))->EndInit();
			this->ResumeLayout(false);

		}
#pragma endregion
	private: System::Void SVGColorChanger_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		svg_preview_update(OG0, OG1, OG2);
		file_update();
	}
	private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
		// Honestly, I sucked making this part of a program even with the usage of AI and slight editing. Guess how many times I failed even with the help of Gemini AI? Twenty-Three.
		// I got wrecked 23 times, which is ironic, because SC-B4 (literally me) is the 23rd Steelcyplace character to gain information I wrote.
		// Extra 6 for sucking at files.
		// And extra 9 for sucking even more.
		// This code is both made by Gemini AI and me. Some parts are either made by me or edited from Gemini AI.
		// Oh, some parts were separated from this code.
		OpenFileDialog^ ofd = gcnew OpenFileDialog();
		ofd->Filter = "SVG Files (*.svg)|*.svg";
		if (ofd->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;
		FileInfo^ filesizejudgement = gcnew FileInfo(ofd->FileName);
		if (filesizejudgement->Length > 2097152) {
			MessageBox::Show("Your chosen exceeds 2MB limit! A 2MB is 2 097 152 bytes. The limits exist because performing things on giant files would take too long.", "Error: Too Big", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		rawSvg = File::ReadAllText(ofd->FileName)->Trim();
		if (!rawSvg->Contains("</svg>") || (!rawSvg->StartsWith("<svg", StringComparison::OrdinalIgnoreCase) && !rawSvg->StartsWith("<?xml", StringComparison::OrdinalIgnoreCase))) {
			MessageBox::Show("No. No way. I am not reading this file! It's either corrupted or you probably ate a part of it.", "Invalid SVG", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		try {
			System::Xml::XmlDocument^ xmlCheck = gcnew System::Xml::XmlDocument();
			xmlCheck->LoadXml(rawSvg);
		}
		catch (System::Xml::XmlException^ ex) {
			MessageBox::Show("This is a corrupted file! Corrupted SVG XML structure:\n" + ex->Message, "Corrupted SVG", MessageBoxButtons::OK, MessageBoxIcon::Error);
			return;
		}
		if (RenderSvgToPreview(ofd->FileName)) {
			System::Collections::Generic::List<String^>^ tagList0 = gcnew System::Collections::Generic::List<String^>();
			System::Collections::Generic::List<String^>^ tagList1 = gcnew System::Collections::Generic::List<String^>();
			System::Collections::Generic::List<String^>^ tagList2 = gcnew System::Collections::Generic::List<String^>();
			svg_preview_update(tagList0, tagList1, tagList2);
			OG0 = tagList0;
			OG1 = tagList1;
			OG2 = tagList2;
			System::IO::File::WriteAllText(System::IO::Path::Combine(baseDir, "origin.svg"), rawSvg, System::Text::Encoding::UTF8);
			this->ImageGroup->Text = L"Предварительный просмотр";
			this->button1->Enabled = true;
			this->button3->Enabled = true;
			this->button4->Enabled = true;
			this->button5->Enabled = true;
			this->button6->Enabled = true;
			this->button7->Enabled = true;
			bool hasColors = tagList1->Count > 0;
			this->RED->Enabled = hasColors;
			this->GREEN->Enabled = hasColors;
			this->BLUE->Enabled = hasColors;
			this->ALPHA->Enabled = tagList2->Count > 0;
			this->ColorButton1->Enabled = true;
		}
	}
	private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
		// I headcanon save and load as sibilings. Since load is AI generated (cuz I never knew how to manupulate SVGs anyway), save is also AI generated.
		// Apologies to these, who hate AI slop, but I never stood a chance doing it anyway! Ah well, at least I edited the AI generated parts at least!
		// 1. I combined some strings into longer ones.
		// 2. AI previosly put TXT and PNG, but I didn't need them both, so I stripped them away. This is SVG only app after all!
		// 3. AI is being generous. It put a no-svg warning, but never heard of "Enabled" feature. It was also removed by me.
		// Plot twist: This was my first C++ code after all! Am I wild? This is what happens, when you start with something hard instead of simple. I did the demonstration.
		String^ workingTxtPath = System::IO::Path::Combine(baseDir, "Text.txt");
		SaveFileDialog^ sfd = gcnew SaveFileDialog();
		sfd->Filter = "SVG File (*.svg)|*.svg";
		sfd->RestoreDirectory = true;
		if (sfd->ShowDialog() != System::Windows::Forms::DialogResult::OK) return;
		try {
			System::IO::File::Copy(workingTxtPath, sfd->FileName, true);
		}
		catch (System::Exception^ ex) { MessageBox::Show("Failed to save file:\n" + ex->Message, "Error", MessageBoxButtons::OK, MessageBoxIcon::Error); }
	}
	private: System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
		saturationupdate(0, 1);
	}
	private: System::Void button5_Click(System::Object^ sender, System::EventArgs^ e) {
		Sepia::Sepia^ form = gcnew Sepia::Sepia();
		if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
			String^ filePath = Path::Combine(baseDir, "Colors.txt");
			if (File::Exists(filePath)) {
				List<String^>^ tagList1 = gcnew List<String^>(File::ReadAllLines(filePath));
				for (int i = 0; i < tagList1->Count; i++) {
					String^ build = Convert::ToString(tagList1[i]);
					c1 = Convert::ToInt16(build->Substring(1, 2), 16), c2 = Convert::ToInt16(build->Substring(3, 2), 16), c3 = Convert::ToInt16(build->Substring(5, 2), 16);
					tagList1[i] = "#" + sepiac(0.393f, 0.769f, 0.189f, c1, form->v) + sepiac(0.349f, 0.686f, 0.168f, c2, form->v) + sepiac(0.272f, 0.534f, 0.131f, c3, form->v);
				}
				listBox_update(listBox1, tagList1, baseDir, "Colors.txt");
			}
			file_update();
		}
	}
	private: System::Void button6_Click(System::Object^ sender, System::EventArgs^ e) {
		Saturation::Saturation^ form = gcnew Saturation::Saturation();
		if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
			saturationupdate(form->v + 1.0f, 1);
		}
	}
	private: System::Void button7_Click(System::Object^ sender, System::EventArgs^ e) {
		Bright::Bright^ form = gcnew Bright::Bright();
		if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK) {
			saturationupdate(1, form->v + 1.0f);
		}
	}
	private: System::Void ColorButton1_Click(System::Object^ sender, System::EventArgs^ e) {
		ColorDialog^ ocd = gcnew ColorDialog();
		if (ocd->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
			color_update(Convert::ToInt32(ocd->Color.R), Convert::ToInt32(ocd->Color.G), Convert::ToInt32(ocd->Color.B));
			file_update();
		}
	}
	private: System::Void listBox2_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (listBox2->SelectedIndex == -1) return;
		this->ALPHA->Value = Convert::ToDecimal(Convert::ToString(listBox2->Items[listBox2->SelectedIndex])->Replace(".", ","));
	}
	private: System::Void Color_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
		color_update(Convert::ToInt32(this->RED->Value), Convert::ToInt32(this->GREEN->Value), Convert::ToInt32(this->BLUE->Value));
		file_update();
	}
	private: System::Void listBox1_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (up || listBox1->SelectedIndex == -1) return;
		String^ chosen = listBox1->SelectedItem->ToString();
		color_update(Convert::ToInt32(chosen->Substring(1, 2), 16), Convert::ToInt32(chosen->Substring(3, 2), 16), Convert::ToInt32(chosen->Substring(5, 2), 16));
		file_update();
	}
	private: System::Void color_update(int r, int g, int b) {
		if (up) return;
		up = true;
		this->RED->Value = r;
		this->GREEN->Value = g;
		this->BLUE->Value = b;
		this->ColorButton1->BackColor = System::Drawing::Color::FromArgb(r, g, b);
		int idx = this->listBox1->SelectedIndex;
		if (idx >= 0) {
			String^ filePath = Path::Combine(baseDir, "Colors.txt");
			List<String^>^ tagList1 = gcnew List<String^>(File::ReadAllLines(filePath));
			if (idx < tagList1->Count) {
				tagList1[idx] = String::Format("#{0:x2}{1:x2}{2:x2}", r, g, b);
				File::WriteAllLines(filePath, tagList1);
				listBox_update(listBox1, tagList1, baseDir, "Colors.txt");
				if (idx < this->listBox1->Items->Count) { this->listBox1->SelectedIndex = idx; }
			}
		}
		up = false;
	}
	private: System::Void listBox_update(System::Windows::Forms::ListBox^ listBox, System::Collections::Generic::List<String^>^ tagList, String^ Dir, String^ name) {
		listBox->BeginUpdate();
		listBox->Items->Clear();
		listBox->Items->AddRange(tagList->ToArray());
		listBox->EndUpdate();
		System::IO::File::WriteAllLines(System::IO::Path::Combine(Dir, name), tagList, System::Text::Encoding::UTF8);
	}
	private: System::Void ALPHA_ValueChanged(System::Object^ sender, System::EventArgs^ e) {
		// Слишком сломался здесь. Бабахнулся вместе с ИИ 5 раз здесь. Последуйтесь за моим путём - поплатитесь!
		if (listBox2->SelectedIndex == -1) return;
		if (up) return;
		up = true;
		int idx = listBox2->SelectedIndex;
		String^ filePath = Path::Combine(baseDir, "Alphas.txt");
		if (File::Exists(filePath)) {
			List<String^>^ tagList2 = gcnew List<String^>(File::ReadAllLines(filePath));
			if (idx >= 0 && idx < tagList2->Count) {
				tagList2[idx] = this->ALPHA->Value.ToString("0.#####", System::Globalization::CultureInfo::InvariantCulture);
				File::WriteAllLines(filePath, tagList2);
				listBox2->Items[idx] = tagList2[idx];
			}
		}
		file_update();
		up = false;
	}
	private: System::Void svg_preview_update(System::Collections::Generic::List<String^>^ list1, System::Collections::Generic::List<String^>^ list2, System::Collections::Generic::List<String^>^ list3) {
		if (up) return;
		up = true;
		list1->Clear();
		list2->Clear();
		list3->Clear();
		int startIdx = 0;
		while ((startIdx = rawSvg->IndexOf('<', startIdx)) != -1) {
			int endIdx = rawSvg->IndexOf('>', startIdx);
			if (endIdx == -1) break;
			String^ tag = rawSvg->Substring(startIdx, (endIdx - startIdx) + 1);
			if (!tag->Contains("opacity") && tag->StartsWith("<st")) tag = tag->Replace("/>", R"( stop-opacity="1"/>)");
			if (tag->StartsWith("<pa") || tag->StartsWith("<g ")) {
				tag = stringedit1(tag, "fill");
				tag = stringedit1(tag, "stroke");
			}
			list1->Add(tag);
			if (tag->Contains("#")) {
				String^ color = tag->Substring(tag->IndexOf('#', 0), 6 + 1);
				String^ alpha = stringedit2(tag, 0);
				if (!dupcheck(color, alpha, list2, list3) && tag[tag->IndexOf('#', 0) + 2] != 'o') {list2->Add(color);list3->Add(alpha);}
				if (tag->Contains(R"(stroke="#)")) {
					color = tag->Substring(tag->IndexOf(R"(stroke="#)", 0) + 8, 6 + 1);
					alpha = stringedit2(tag, tag->IndexOf("stroke-opacity=", 0));
					if (!dupcheck(color, alpha, list2, list3) && tag[tag->IndexOf('#', tag->IndexOf('#', 0) + 1) + 2] != 'o') { list2->Add(color);list3->Add(alpha); }
				}
			}
			startIdx = endIdx + 1;
		}
		System::IO::File::WriteAllLines(System::IO::Path::Combine(baseDir, "Text.txt"), list1, System::Text::Encoding::UTF8);
		listBox_update(listBox1, list2, baseDir, "Colors.txt");
		listBox_update(listBox2, list3, baseDir, "Alphas.txt");
		up = false;
	}
	private: System::Void ImageCreation(HRESULT hr, ID2D1DeviceContext5* pDC5, IStream* pSvgStream, IWICBitmap* pWicBitmap) {
		if (SUCCEEDED(hr) && pSvgStream) {
			ID2D1SvgDocument* pSvgDoc = nullptr;
			hr = pDC5->CreateSvgDocument(pSvgStream, D2D1::SizeF((float)canvasSize, (float)canvasSize), &pSvgDoc);
			if (SUCCEEDED(hr) && pSvgDoc) {
				ID2D1SvgElement* pRoot = nullptr;
				pSvgDoc->GetRoot(&pRoot);
				if (pRoot) {
					D2D1_SVG_VIEWBOX viewBox;
					if (SUCCEEDED(pRoot->GetAttributeValue(L"viewBox", D2D1_SVG_ATTRIBUTE_POD_TYPE_VIEWBOX, &viewBox, sizeof(viewBox)))) {
						vbX = viewBox.x;
						vbY = viewBox.y;
						svgW = viewBox.width;
						svgH = viewBox.height;
					}
					else {
						D2D1_SVG_LENGTH widthLen = {}, heightLen = {};
						if (SUCCEEDED(pRoot->GetAttributeValue(L"width", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH, &widthLen, sizeof(widthLen)))) {
							svgW = widthLen.value;
						}
						if (SUCCEEDED(pRoot->GetAttributeValue(L"height", D2D1_SVG_ATTRIBUTE_POD_TYPE_LENGTH, &heightLen, sizeof(heightLen)))) {
							svgH = heightLen.value;
						}
					}
					pRoot->Release();
				}
				if (svgW <= 0.0f) svgW = (float)canvasSize;
				if (svgH <= 0.0f) svgH = (float)canvasSize;
				scale = min((float)canvasSize / svgW, (float)canvasSize / svgH);
				offsetX = ((float)canvasSize - (svgW * scale)) / 2.0f;
				offsetY = ((float)canvasSize - (svgH * scale)) / 2.0f;
				D2D1::Matrix3x2F transform = D2D1::Matrix3x2F::Translation(-vbX, -vbY) * D2D1::Matrix3x2F::Scale(scale, scale) * D2D1::Matrix3x2F::Translation(offsetX, offsetY);
				pDC5->BeginDraw();
				pDC5->Clear(D2D1::ColorF(0, 0.0f));
				pDC5->SetTransform(transform);
				pDC5->DrawSvgDocument(pSvgDoc);
				pDC5->EndDraw();
				svgRendered = true;
				pSvgDoc->Release();
			}
			pSvgStream->Release();
		}
		if (fullBmp != nullptr) {
			delete fullBmp;
			fullBmp = nullptr;
		}
		fullBmp = gcnew Bitmap(canvasSize, canvasSize);
		if (svgRendered) {
			fullBmp = gcnew Bitmap(canvasSize, canvasSize, System::Drawing::Imaging::PixelFormat::Format32bppPArgb);
			System::Drawing::Rectangle rect(0, 0, canvasSize, canvasSize);
			System::Drawing::Imaging::BitmapData^ bmpData = fullBmp->LockBits(rect, System::Drawing::Imaging::ImageLockMode::WriteOnly, System::Drawing::Imaging::PixelFormat::Format32bppPArgb);
			pWicBitmap->CopyPixels(nullptr, bmpData->Stride, bmpData->Stride * canvasSize, static_cast<BYTE*>(bmpData->Scan0.ToPointer()));
			fullBmp->UnlockBits(bmpData);
		}
	}
	private: System::Void file_update() {
		if (String::IsNullOrEmpty(rawSvg)) return;
		int startIdx = 0;
		System::Collections::Generic::List<String^>^ tagList0 = gcnew System::Collections::Generic::List<String^>();
		while ((startIdx = rawSvg->IndexOf('<', startIdx)) != -1) {
			int endIdx = rawSvg->IndexOf('>', startIdx);
			if (endIdx == -1) break;
			String^ tag = rawSvg->Substring(startIdx, (endIdx - startIdx) + 1);
			if (!tag->Contains("opacity") && tag->StartsWith("<st")) tag = tag->Replace("/>", R"( stop-opacity="1"/>)");
			if (tag->StartsWith("<pa") || tag->StartsWith("<g ")) {
				tag = stringedit1(tag, "fill");
				tag = stringedit1(tag, "stroke");
			}
			if (tag->StartsWith("<st")) {
				for (int i = 0; i < OG1->Count; i++) {
					tag = stringedit3(tag, "stop", i);
				}
			}
			if ((tag->StartsWith("<pa") || tag->StartsWith("<g ")) && tag->Contains("#")) {
				for (int i = 0; i < OG1->Count; i++) {
					tag = stringedit3(tag, "fill", i);
					tag = stringedit3(tag, "stroke", i);
				}
			}
			tagList0->Add(tag);
			startIdx = endIdx + 1;
		}
		String^ workingTxtPath = System::IO::Path::Combine(baseDir, "Text.txt");
		System::IO::File::WriteAllLines(workingTxtPath, tagList0, System::Text::Encoding::UTF8);
		RenderSvgToPreview(workingTxtPath);
	}
	private: System::Void saturationupdate(float s, float b) {
		String^ filePath = Path::Combine(baseDir, "Colors.txt");
		if (File::Exists(filePath)) {
			List<String^>^ tagList1 = gcnew List<String^>(File::ReadAllLines(filePath));
			for (int i = 0; i < tagList1->Count; i++) {
				String^ build = Convert::ToString(tagList1[i]);
				c1 = Convert::ToInt16(build->Substring(1, 2), 16), c2 = Convert::ToInt16(build->Substring(3, 2), 16), c3 = Convert::ToInt16(build->Substring(5, 2), 16);
				l = c1 * 0.2126f + c2 * 0.7152f + c3 * 0.0722f;
				tagList1[i] = "#" + hexc(c1, s, b) + hexc(c2, s, b) + hexc(c3, s, b);
			}
			listBox_update(listBox1, tagList1, baseDir, "Colors.txt");
		}
		file_update();
	}
	private: bool RenderSvgToPreview(String^ svgFilePath) {
		// Последний момент, когда меня разгромил ИИ. 23+6+9+5+1=44. 44? Даже с ИИ это сложно- ADRIEN.
		HRESULT hrInit = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
		pin_ptr<const wchar_t> svgPath = PtrToStringChars(svgFilePath);
		IWICImagingFactory* pWicFactory = nullptr;
		HRESULT localHr = CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pWicFactory));
		if (FAILED(localHr) || !pWicFactory) { MessageBox::Show(L"Ошибка WIC Factory."); return false; }
		IWICBitmap* pWicBitmap = nullptr;
		localHr = pWicFactory->CreateBitmap(canvasSize, canvasSize, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnDemand, &pWicBitmap);
		if (FAILED(localHr) || !pWicBitmap) { pWicFactory->Release(); MessageBox::Show(L"Ошибка WIC Bitmap."); return false; }
		ID2D1Factory6* pD2DFactory = nullptr;
		localHr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &pD2DFactory);
		if (FAILED(localHr) || !pD2DFactory) { pWicBitmap->Release(); pWicFactory->Release(); return false; }
		ID2D1RenderTarget* pRenderTarget = nullptr;
		D2D1_RENDER_TARGET_PROPERTIES rtProps = D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED));
		localHr = pD2DFactory->CreateWicBitmapRenderTarget(pWicBitmap, rtProps, &pRenderTarget);
		if (FAILED(localHr) || !pRenderTarget) { pD2DFactory->Release(); pWicBitmap->Release(); pWicFactory->Release(); return false; }
		ID2D1DeviceContext5* pDC5 = nullptr;
		localHr = pRenderTarget->QueryInterface(__uuidof(ID2D1DeviceContext5), (void**)&pDC5);
		if (FAILED(localHr) || !pDC5) {
			pRenderTarget->Release(); pD2DFactory->Release(); pWicBitmap->Release(); pWicFactory->Release();
			MessageBox::Show(L"Ваша Windows не поддерживает ID2D1DeviceContext5. Плохо!");
			return false;
		}
		svgW = (float)canvasSize, svgH = (float)canvasSize;
		vbX = 0.0f, vbY = 0.0f;
		scale = 1.0f, offsetX = 0.0f, offsetY = 0.0f;
		svgRendered = false;
		IStream* pSvgStream = nullptr;
		localHr = SHCreateStreamOnFileEx(svgPath, STGM_READ, FILE_ATTRIBUTE_NORMAL, FALSE, nullptr, &pSvgStream);
		ImageCreation(localHr, pDC5, pSvgStream, pWicBitmap);
		pDC5->Release(); pRenderTarget->Release(); pD2DFactory->Release();
		pWicBitmap->Release(); pWicFactory->Release();
		if (svgRendered && fullBmp != nullptr && pictureBox1 != nullptr) {
			int cropW = max(1, (int)(svgW * scale));
			int cropH = max(1, (int)(svgH * scale));
			int cropX = max(0, (int)offsetX);
			int cropY = max(0, (int)offsetY);
			if (cropX + cropW > (int)canvasSize) cropW = (int)canvasSize - cropX;
			if (cropY + cropH > (int)canvasSize) cropH = (int)canvasSize - cropY;
			System::Drawing::Rectangle cropRect(cropX, cropY, cropW, cropH);
			Bitmap^ croppedBmp = fullBmp->Clone(cropRect, fullBmp->PixelFormat);
			delete fullBmp;
			fullBmp = nullptr;
			if (pictureBox1->Image != nullptr) { delete pictureBox1->Image; }
			croppedBmp->Save(System::IO::Path::Combine(baseDir, "Preview.png"), System::Drawing::Imaging::ImageFormat::Png);
			pictureBox1->Image = croppedBmp;
			pictureBox1->SizeMode = PictureBoxSizeMode::Zoom;
			return true;
		}
		return false;
	}
	private: bool dupcheck(String^ color, String^ alpha, System::Collections::Generic::List<String^>^ list2, System::Collections::Generic::List<String^>^ list3) {
		for (int i = 0; i < list2->Count; i++) if (list2[i] == color && list3[i] == alpha) return true;
		return false;
	}
	private: String^ stringedit1(String^ a, String^ b) {
		String^ c = b+R"(-opacity="1")";
		String^ d = b+R"(-opacity="0")";
		if (!a->Contains(b + "-opacity") && !a->Contains(b + R"(="url)")) {
			a = a->Replace(b + "=", c + " " + b + "=");
			if (a->Contains(b + R"(="none")")) {
				a = a->Replace(b + R"(="none")", d + " " + b + R"(="#000000")");
				a = a->Replace(c+" "+d, d);
			}
		}
		return a;
	}
	private: String^ stringedit2(String^ b, int index) {
		if (b->Contains("opacity=") && index != -1) {
			int t = b->IndexOf("opacity=", index);
			if (t != -1) {
				int u = -1 == b->IndexOf(' ', t) ? 2835 : b->IndexOf(' ', t);
				int v = -1 == b->IndexOf('/', t) ? 2835 : b->IndexOf('/', t);
				int w = u < v ? u : v;
				v = -1 == b->IndexOf('>', t) ? 2835 : b->IndexOf('>', t);
				w = w < v ? w : v;
				return b->Substring(t + 9, w - (t + 9) - 1);
			}
		}
		return "1";
	}
	private: String^ stringedit3(String^ a, String^ b, int index) {
		String^ dif = (b == "stop") ? "stop-color" : b;
		if (!a->Contains(b+R"(="url)") && a->Contains(dif + R"(=")" + OG1[index] + R"(")") && a->Contains(b + R"(-opacity=")" + OG2[index] + R"(")")) {
			a = a->Replace(b + R"(-opacity=")" + OG2[index] + R"(")", b + R"(-opacity=")" + Convert::ToString(listBox2->Items[index]) + R"(")")
				->Replace(dif + R"(=")" + OG1[index] + R"(")", dif + R"(=")" + Convert::ToString(listBox1->Items[index]) + R"(")");
		}
		return a;
	}
	private: String^ hexc(int c, float s, float b) {
		c = static_cast<int>(std::round((l + s * (c - l)) * b));
		c = c > 0 ? c : 0;
		c = c > 255 ? 255 : c;
		return c.ToString("x2");
	}
	private: String^ sepiac(float a, float b, float c, int d, float e) {
		return Math::Min(255, static_cast<int>(std::round(d + (c1 * a + c2 * b + c3 * c - d) * e))).ToString("x2");
	}
};
}
