#pragma once
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <msclr/marshal_cppstd.h> 

struct Customer {
    int id;
    std::string name;
    int arrivalTime;
    int serviceTime;
    int waitTime;
    bool isPriority;
};

struct Node {
    Customer info;
    Node* next;
};

namespace QueueSystemGUI {

    using namespace System;
    using namespace System::ComponentModel;
    using namespace System::Collections;
    using namespace System::Windows::Forms;
    using namespace System::Drawing;

    public ref class MyForm : public System::Windows::Forms::Form
    {
    private:
        Node* front = nullptr;
        Node* rear = nullptr;
        int queueSize = 0;
        int nextId = 1;

        int totalServed = 0;
        int totalWaitTime = 0;
        int currentTime = 0;
        int teller1Free = 0;
        int teller2Free = 0;

        array<String^>^ names;
        int nameIdx = 0;

        void customEnqueue(Customer c) {
            Node* newNode = new Node();
            newNode->info = c;
            newNode->next = nullptr;
            if (rear == nullptr) {
                front = newNode;
                rear = newNode;
            }
            else {
                rear->next = newNode;
                rear = newNode;
            }
            queueSize++;
        }

        Customer customDequeue() {
            Customer c = front->info;
            Node* temp = front;
            front = front->next;
            if (front == nullptr) rear = nullptr;
            delete temp;
            queueSize--;
            return c;
        }

        bool isQueueEmpty() {
            return front == nullptr;
        }

        void addRandomCustomer() {
            Customer c;
            c.id = nextId++;

            String^ managedName = names[nameIdx % 10];
            nameIdx++;
            c.name = msclr::interop::marshal_as<std::string>(managedName);

            c.arrivalTime = currentTime;
            c.serviceTime = 2 + rand() % 6;
            c.waitTime = 0;
            c.isPriority = (rand() % 5 == 0);

            if (c.isPriority) {
                Node* newNode = new Node();
                newNode->info = c;
                newNode->next = front;
                front = newNode;
                if (rear == nullptr) rear = newNode;
                queueSize++;
                listBox1->Items->Add("[VIP Bank Client] #" + c.id + " (" + managedName + ") arrived!");
            }
            else {
                customEnqueue(c);
                listBox1->Items->Add("Client #" + c.id + " (" + managedName + ") arrived | Needs: " + c.serviceTime + " min");
            }
        }

        void serveCustomers() {
            if (teller1Free <= currentTime && !isQueueEmpty()) {
                Customer c = customDequeue();
                c.waitTime = currentTime - c.arrivalTime;
                teller1Free = currentTime + c.serviceTime;
                totalWaitTime += c.waitTime;
                totalServed++;
                String^ mName = msclr::interop::marshal_as<String^>(c.name);
                listBox1->Items->Add(" -> Teller 1 serving: " + mName + " | Waited: " + c.waitTime + " min");
            }

            if (teller2Free <= currentTime && !isQueueEmpty()) {
                Customer c = customDequeue();
                c.waitTime = currentTime - c.arrivalTime;
                teller2Free = currentTime + c.serviceTime;
                totalWaitTime += c.waitTime;
                totalServed++;
                String^ mName = msclr::interop::marshal_as<String^>(c.name);
                listBox1->Items->Add(" -> Teller 2 serving: " + mName + " | Waited: " + c.waitTime + " min");
            }
        }

        void updateStatus() {
            label2->Text = "Waiting in Line: " + queueSize + " | Served: " + totalServed + " | Bank Clock: " + currentTime + " min";
        }

    public:
        MyForm(void)
        {
            InitializeComponent();
            srand(static_cast<unsigned int>(time(0)));
            names = gcnew array<String^>{ "Ahmed", "Sara", "Mohamed", "Fatima", "Ali", "Nour", "Omar", "Layla", "Hassan", "Rania" };
        }

    protected:
        ~MyForm()
        {
            if (components)
            {
                delete components;
            }
            while (front != nullptr) {
                customDequeue();
            }
        }

    private: System::Windows::Forms::ListBox^ listBox1;
    private: System::Windows::Forms::TextBox^ textBox1;
    private: System::Windows::Forms::Label^ label1;
    private: System::Windows::Forms::TextBox^ txtName;
    private: System::Windows::Forms::Label^ lblName;
    private: System::Windows::Forms::Button^ button1;
    private: System::Windows::Forms::Button^ button2;
    private: System::Windows::Forms::Button^ button3;
    private: System::Windows::Forms::Button^ button4;
    private: System::Windows::Forms::Label^ label2;
    private: System::Windows::Forms::Button^ btnStats;
    private: System::Windows::Forms::Button^ btnSave;
    private: System::Windows::Forms::Button^ btnSimulate;
    private: System::Windows::Forms::TextBox^ txtSimTime;
    private: System::Windows::Forms::Label^ lblSim;

    private: System::Windows::Forms::CheckBox^ chkVIP;

    private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
           void InitializeComponent(void)
           {
               this->listBox1 = (gcnew System::Windows::Forms::ListBox());
               this->textBox1 = (gcnew System::Windows::Forms::TextBox());
               this->label1 = (gcnew System::Windows::Forms::Label());
               this->txtName = (gcnew System::Windows::Forms::TextBox());
               this->lblName = (gcnew System::Windows::Forms::Label());
               this->button1 = (gcnew System::Windows::Forms::Button());
               this->button2 = (gcnew System::Windows::Forms::Button());
               this->button3 = (gcnew System::Windows::Forms::Button());
               this->button4 = (gcnew System::Windows::Forms::Button());
               this->label2 = (gcnew System::Windows::Forms::Label());
               this->btnStats = (gcnew System::Windows::Forms::Button());
               this->btnSave = (gcnew System::Windows::Forms::Button());
               this->btnSimulate = (gcnew System::Windows::Forms::Button());
               this->txtSimTime = (gcnew System::Windows::Forms::TextBox());
               this->lblSim = (gcnew System::Windows::Forms::Label());
               this->chkVIP = (gcnew System::Windows::Forms::CheckBox());
               this->SuspendLayout();
               // 
               // listBox1
               // 
               this->listBox1->FormattingEnabled = true;
               this->listBox1->ItemHeight = 31;
               this->listBox1->Location = System::Drawing::Point(104, 110);
               this->listBox1->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->listBox1->Name = L"listBox1";
               this->listBox1->Size = System::Drawing::Size(698, 531);
               this->listBox1->TabIndex = 0;
               // 
               // lblName
               // 
               this->lblName->AutoSize = true;
               this->lblName->Location = System::Drawing::Point(25, 20);
               this->lblName->Margin = System::Windows::Forms::Padding(6, 0, 6, 0);
               this->lblName->Name = L"lblName";
               this->lblName->Size = System::Drawing::Size(155, 31);
               this->lblName->TabIndex = 13;
               this->lblName->Text = L"Client Name:";
               // 
               // txtName
               // 
               this->txtName->Location = System::Drawing::Point(190, 17);
               this->txtName->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->txtName->Name = L"txtName";
               this->txtName->Size = System::Drawing::Size(150, 38);
               this->txtName->TabIndex = 14;
               // 
               // chkVIP
               // 
               this->chkVIP->AutoSize = true;
               this->chkVIP->ForeColor = System::Drawing::Color::OrangeRed;
               this->chkVIP->Location = System::Drawing::Point(360, 19);
               this->chkVIP->Name = L"chkVIP";
               this->chkVIP->Size = System::Drawing::Size(130, 35);
               this->chkVIP->TabIndex = 15;
               this->chkVIP->Text = L"VIP Client";
               this->chkVIP->UseVisualStyleBackColor = true;
               // 
               // textBox1
               // 
               this->textBox1->Location = System::Drawing::Point(190, 62);
               this->textBox1->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->textBox1->Name = L"textBox1";
               this->textBox1->Size = System::Drawing::Size(150, 38);
               this->textBox1->TabIndex = 1;
               // 
               // label1
               // 
               this->label1->AutoSize = true;
               this->label1->Location = System::Drawing::Point(25, 65);
               this->label1->Margin = System::Windows::Forms::Padding(6, 0, 6, 0);
               this->label1->Name = L"label1";
               this->label1->Size = System::Drawing::Size(158, 31);
               this->label1->TabIndex = 2;
               this->label1->Text = L"Service Time:";
               // 
               // button1
               // 
               this->button1->BackColor = System::Drawing::Color::MediumSeaGreen;
               this->button1->FlatAppearance->BorderSize = 0;
               this->button1->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->button1->ForeColor = System::Drawing::Color::White;
               this->button1->Location = System::Drawing::Point(814, 110);
               this->button1->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->button1->Name = L"button1";
               this->button1->Size = System::Drawing::Size(169, 68);
               this->button1->TabIndex = 3;
               this->button1->Text = L"Add Manual";
               this->button1->UseVisualStyleBackColor = false;
               this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
               // 
               // button2
               // 
               this->button2->BackColor = System::Drawing::Color::IndianRed;
               this->button2->FlatAppearance->BorderSize = 0;
               this->button2->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->button2->ForeColor = System::Drawing::Color::White;
               this->button2->Location = System::Drawing::Point(814, 200);
               this->button2->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->button2->Name = L"button2";
               this->button2->Size = System::Drawing::Size(169, 65);
               this->button2->TabIndex = 4;
               this->button2->Text = L"Serve Next";
               this->button2->UseVisualStyleBackColor = false;
               this->button2->Click += gcnew System::EventHandler(this, &MyForm::button2_Click);
               // 
               // button3
               // 
               this->button3->BackColor = System::Drawing::Color::DodgerBlue;
               this->button3->FlatAppearance->BorderSize = 0;
               this->button3->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->button3->ForeColor = System::Drawing::Color::White;
               this->button3->Location = System::Drawing::Point(814, 290);
               this->button3->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->button3->Name = L"button3";
               this->button3->Size = System::Drawing::Size(169, 63);
               this->button3->TabIndex = 5;
               this->button3->Text = L"View Front";
               this->button3->UseVisualStyleBackColor = false;
               this->button3->Click += gcnew System::EventHandler(this, &MyForm::button3_Click);
               // 
               // button4
               // 
               this->button4->BackColor = System::Drawing::Color::SlateGray;
               this->button4->FlatAppearance->BorderSize = 0;
               this->button4->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->button4->ForeColor = System::Drawing::Color::White;
               this->button4->Location = System::Drawing::Point(814, 380);
               this->button4->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->button4->Name = L"button4";
               this->button4->Size = System::Drawing::Size(169, 62);
               this->button4->TabIndex = 6;
               this->button4->Text = L"Clear All";
               this->button4->UseVisualStyleBackColor = false;
               this->button4->Click += gcnew System::EventHandler(this, &MyForm::button4_Click);
               // 
               // btnStats
               // 
               this->btnStats->BackColor = System::Drawing::Color::DarkGoldenrod;
               this->btnStats->FlatAppearance->BorderSize = 0;
               this->btnStats->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->btnStats->ForeColor = System::Drawing::Color::White;
               this->btnStats->Location = System::Drawing::Point(814, 470);
               this->btnStats->Name = L"btnStats";
               this->btnStats->Size = System::Drawing::Size(169, 62);
               this->btnStats->TabIndex = 8;
               this->btnStats->Text = L"Bank Stats";
               this->btnStats->UseVisualStyleBackColor = false;
               this->btnStats->Click += gcnew System::EventHandler(this, &MyForm::btnStats_Click);
               // 
               // btnSave
               // 
               this->btnSave->BackColor = System::Drawing::Color::DarkCyan;
               this->btnSave->FlatAppearance->BorderSize = 0;
               this->btnSave->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->btnSave->ForeColor = System::Drawing::Color::White;
               this->btnSave->Location = System::Drawing::Point(814, 560);
               this->btnSave->Name = L"btnSave";
               this->btnSave->Size = System::Drawing::Size(169, 62);
               this->btnSave->TabIndex = 9;
               this->btnSave->Text = L"Save Report";
               this->btnSave->UseVisualStyleBackColor = false;
               this->btnSave->Click += gcnew System::EventHandler(this, &MyForm::btnSave_Click);
               // 
               // lblSim
               // 
               this->lblSim->AutoSize = true;
               this->lblSim->Location = System::Drawing::Point(350, 65);
               this->lblSim->Name = L"lblSim";
               this->lblSim->Size = System::Drawing::Size(120, 31);
               this->lblSim->TabIndex = 10;
               this->lblSim->Text = L"Sim Mins:";
               // 
               // txtSimTime
               // 
               this->txtSimTime->Location = System::Drawing::Point(480, 62);
               this->txtSimTime->Name = L"txtSimTime";
               this->txtSimTime->Size = System::Drawing::Size(80, 38);
               this->txtSimTime->TabIndex = 11;
               // 
               // btnSimulate
               // 
               this->btnSimulate->BackColor = System::Drawing::Color::Indigo;
               this->btnSimulate->FlatAppearance->BorderSize = 0;
               this->btnSimulate->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
               this->btnSimulate->ForeColor = System::Drawing::Color::White;
               this->btnSimulate->Location = System::Drawing::Point(580, 58);
               this->btnSimulate->Name = L"btnSimulate";
               this->btnSimulate->Size = System::Drawing::Size(222, 45);
               this->btnSimulate->TabIndex = 12;
               this->btnSimulate->Text = L"Run Auto Sim";
               this->btnSimulate->UseVisualStyleBackColor = false;
               this->btnSimulate->Click += gcnew System::EventHandler(this, &MyForm::btnSimulate_Click);
               // 
               // label2
               // 
               this->label2->AutoSize = true;
               this->label2->BackColor = System::Drawing::Color::DimGray;
               this->label2->ForeColor = System::Drawing::Color::White;
               this->label2->Location = System::Drawing::Point(98, 681);
               this->label2->Margin = System::Windows::Forms::Padding(6, 0, 6, 0);
               this->label2->Name = L"label2";
               this->label2->Size = System::Drawing::Size(332, 31);
               this->label2->TabIndex = 7;
               this->label2->Text = L"Bank is open. Queue is empty.";
               // 
               // MyForm
               // 
               this->AutoScaleDimensions = System::Drawing::SizeF(14, 31);
               this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
               this->ClientSize = System::Drawing::Size(1171, 763);
               this->Controls->Add(this->chkVIP);
               this->Controls->Add(this->lblName);
               this->Controls->Add(this->txtName);
               this->Controls->Add(this->btnStats);
               this->Controls->Add(this->btnSave);
               this->Controls->Add(this->lblSim);
               this->Controls->Add(this->txtSimTime);
               this->Controls->Add(this->btnSimulate);
               this->Controls->Add(this->label2);
               this->Controls->Add(this->button4);
               this->Controls->Add(this->button3);
               this->Controls->Add(this->button2);
               this->Controls->Add(this->button1);
               this->Controls->Add(this->label1);
               this->Controls->Add(this->textBox1);
               this->Controls->Add(this->listBox1);
               this->Font = (gcnew System::Drawing::Font(L"Segoe UI", 13.8F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
                   static_cast<System::Byte>(0)));
               this->Margin = System::Windows::Forms::Padding(6, 5, 6, 5);
               this->Name = L"MyForm";
               this->Opacity = 1.0;
               this->Text = L"Bank Queuing System Simulation";
               this->ResumeLayout(false);
               this->PerformLayout();

           }
#pragma endregion

    private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
        if (!String::IsNullOrEmpty(textBox1->Text)) {
            Customer c;
            c.id = nextId++;

            if (!String::IsNullOrWhiteSpace(txtName->Text)) {
                c.name = msclr::interop::marshal_as<std::string>(txtName->Text);
            }
            else {
                c.name = "Client_" + std::to_string(c.id);
            }

            c.serviceTime = System::Convert::ToInt32(textBox1->Text);
            c.arrivalTime = currentTime;
            c.waitTime = 0;

            c.isPriority = chkVIP->Checked;

            if (c.isPriority) {
                Node* newNode = new Node();
                newNode->info = c;
                newNode->next = front;
                front = newNode;
                if (rear == nullptr) rear = newNode;
                queueSize++;

                String^ managedName = msclr::interop::marshal_as<String^>(c.name);
                listBox1->Items->Add("[VIP] " + managedName + " jumped the line! | Needs: " + c.serviceTime + " min");
            }
            else {
                customEnqueue(c);
                String^ managedName = msclr::interop::marshal_as<String^>(c.name);
                listBox1->Items->Add(managedName + " joined line | Needs: " + c.serviceTime + " min");
            }

            textBox1->Clear();
            txtName->Clear();
            chkVIP->Checked = false;
            textBox1->Focus();
            updateStatus();
        }
        else {
            MessageBox::Show("Please enter service time first!");
        }
    }

    private: System::Void button2_Click(System::Object^ sender, System::EventArgs^ e) {
        currentTime++;
        if (!isQueueEmpty()) {
            serveCustomers();
        }
        else {
            MessageBox::Show("No clients waiting in line!");
        }
        updateStatus();
    }

    private: System::Void button3_Click(System::Object^ sender, System::EventArgs^ e) {
        if (!isQueueEmpty()) {
            Customer c = front->info;
            String^ managedName = msclr::interop::marshal_as<String^>(c.name);
            MessageBox::Show("Next client in line is: " + managedName + " (Needs: " + c.serviceTime + " min)");
        }
        else {
            MessageBox::Show("Line is empty!");
        }
    }

    private: System::Void button4_Click(System::Object^ sender, System::EventArgs^ e) {
        while (front != nullptr) {
            customDequeue();
        }
        listBox1->Items->Clear();
        totalServed = 0;
        totalWaitTime = 0;
        currentTime = 0;
        teller1Free = 0;
        teller2Free = 0;
        updateStatus();
        MessageBox::Show("Bank system completely reset!");
    }

    private: System::Void btnSimulate_Click(System::Object^ sender, System::EventArgs^ e) {
        if (!String::IsNullOrEmpty(txtSimTime->Text)) {
            int mins;
            if (!Int32::TryParse(txtSimTime->Text, mins)) {
                MessageBox::Show("Please enter a valid number!");
                return;
            }
            if (mins < 1 || mins > 200) {
                MessageBox::Show("Please enter between 1 and 200 minutes.");
                return;
            }

            listBox1->Items->Add("=== Bank Simulation Started for " + mins + " minutes ===");
            int nextArrival = currentTime;

            for (int t = 0; t < mins; t++) {
                currentTime++;
                if (currentTime >= nextArrival) {
                    addRandomCustomer();
                    nextArrival = currentTime + 2 + rand() % 3;
                }
                serveCustomers();
            }

            listBox1->Items->Add("=== Simulation Done! Bank Clock: " + currentTime + " min ===");
            txtSimTime->Clear();
            updateStatus();
        }
        else {
            MessageBox::Show("Please enter simulation minutes!");
        }
    }

    private: System::Void btnStats_Click(System::Object^ sender, System::EventArgs^ e) {
        int avgWait = (totalServed > 0) ? (totalWaitTime / totalServed) : 0;
        String^ stats = "--- BANK PERFORMANCE ---\n" +
            "Bank Clock Time: " + currentTime + " min\n" +
            "Total Clients Served: " + totalServed + "\n" +
            "Clients Still Waiting: " + queueSize + "\n" +
            "Avg Wait Time: " + avgWait + " min\n" +
            "Teller 1 Free At: " + teller1Free + " min\n" +
            "Teller 2 Free At: " + teller2Free + " min";
        MessageBox::Show(stats, "Bank Statistics");
    }

    private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
        std::ofstream file("bank_report.txt");
        if (!file) {
            MessageBox::Show("Error opening file!");
            return;
        }
        int avgWait = (totalServed > 0) ? (totalWaitTime / totalServed) : 0;
        file << "=== Bank Queuing System Report ===\n";
        file << "Bank Clock Time: " << currentTime << " min\n";
        file << "Total Served   : " << totalServed << "\n";
        file << "Still Waiting  : " << queueSize << "\n";
        if (totalServed > 0) {
            file << "Avg Wait Time  : " << avgWait << " min\n";
        }
        file.close();
        MessageBox::Show("Report successfully saved to 'bank_report.txt' in your project folder!");
    }
    };
}