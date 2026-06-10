#include "datecontrlbox.h"

Datecontrlbox::Datecontrlbox(QWidget *parent) : QWidget(parent)
{
    this->tag=0;
    this->mainlayout=new QHBoxLayout(this);
    this->setLayout(this->mainlayout);
    this->remind=new QLabel("请选择日期：",this);
    this->change=new QPushButton("选择",this);
    this->datecontrl=new QCalendarWidget(this);
    this->mainlayout->addStretch(1);
    this->mainlayout->addWidget(this->remind);
    this->mainlayout->addWidget(this->change);
    this->mainlayout->addWidget(this->datecontrl);
    this->datecontrl->hide();
    this->mainlayout->addStretch(1);

    connect(this->change,SIGNAL(clicked()),this,SLOT(changeshowmodel()));
    connect(this->datecontrl,SIGNAL(clicked(QDate)),this,SLOT(getdate(QDate)));
}

void Datecontrlbox::changeshowmodel()
{
    if(this->tag)
    {
        this->datecontrl->hide();
        this->tag=0;
        this->change->setText("选择");
    }
    else {
        this->datecontrl->show();
        this->tag=1;
        this->change->setText("收起");
    }
}

void Datecontrlbox::getdate(QDate date)
{
    emit senddate(date.toString("yyyyMMdd"));
}
