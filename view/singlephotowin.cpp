#include "singlephotowin.h"

SinglePhotowin::SinglePhotowin(QWidget *parent) : QWidget(parent)
{
    this->setWindowTitle("照片");
    this->setFixedSize(600,700);
    this->setWindowIcon(QIcon(":/image/执法记录仪.png"));

    this->mainlayout=new QVBoxLayout(this);
    this->setLayout(this->mainlayout);

    this->backbox=new QWidget(this);
    this->backlayout=new QHBoxLayout(this->backbox);
    this->backbox->setLayout(this->backlayout);
    this->back=new QPushButton("←",this);
    this->roll=new QPushButton("旋转",this);
    this->backlayout->addWidget(this->back);
    this->backlayout->addStretch(2);
    this->backlayout->addWidget(this->roll);
    //引入外部样式文件
    QFile file(":/qss/setwin.qss");
    if(file.exists())                       //判断文件是否存在
    {
        file.open(QFile::ReadOnly);            //以只读的方式打开
        QString styleSheet =QLatin1String(file.readAll());        //读取文件，以字符串形式存储
        this->setStyleSheet(styleSheet);           //为当前窗口设置全局模式
        file.close();              //关闭文件
    }

    this->contentbox=new QWidget(this);
    this->contentlayout=new QHBoxLayout(this->contentbox);
    this->contentbox->setLayout(this->contentlayout);
    this->content=new QLabel(this->contentbox);
    this->content->setPixmap(QPixmap(":/image/测试图片.png").scaled(580,326));
    this->contentlayout->addStretch(1);
    this->contentlayout->addWidget(this->content);
    this->contentlayout->addStretch(1);

    this->mainlayout->addWidget(this->backbox,1);
    this->mainlayout->addWidget(this->contentbox,8);

    connect(this->back,SIGNAL(clicked()),this,SLOT(toback()));
    connect(this->roll,SIGNAL(clicked()),this,SLOT(rotateimage()));
}

void SinglePhotowin::setcontent(QString photopath)
{
    this->content->setPixmap(QPixmap(photopath).scaled(580,326));
}

void SinglePhotowin::wheelEvent(QWheelEvent *event)
{
    double scaleFactor = 1.1; // 设置每次缩放的倍数，这里是1.1倍，可根据需求修改
       double maxScale = 3.0;   // 最大缩放倍数
       double minScale = 0.5;   // 最小缩放倍数

       QPoint mousePos = event->pos();
       QMatrix matrix;
       if (event->delta() > 0 && currentScale < maxScale)
       {
           // 滚轮向前滚动，放大图片，且不超过最大缩放倍数
           matrix.scale(scaleFactor, scaleFactor);
           currentScale *= scaleFactor;
       }
       else if (event->delta() < 0 && currentScale > minScale)
       {
           // 滚轮向后滚动，缩小图片，且不小于最小缩放倍数
           matrix.scale(1 / scaleFactor, 1 / scaleFactor);
           currentScale /= scaleFactor;
       }
       QPixmap transformedPixmap = content->pixmap()->transformed(matrix);
       QPoint offset = mousePos - (mousePos * currentScale);
       content->setPixmap(transformedPixmap);
       content->move(content->pos() + offset);
       // 调整QLabel大小
       content->resize(transformedPixmap.size());
}

void SinglePhotowin::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
           {
               dragStartPosition = event->pos();
               isDragging = true;
    }
}

void SinglePhotowin::mouseMoveEvent(QMouseEvent *event)
{
    if (isDragging)
     {
         QPoint offset = event->pos() - dragStartPosition;
         content->move(content->pos() + offset);
         dragStartPosition = event->pos();
     }
     // 根据图片大小调整QLabel大小
     content->resize(content->pixmap()->size());
}

void SinglePhotowin::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
           {
               isDragging = false;
           }
}
void SinglePhotowin::rotateimage()
{
    QMatrix matrix;
    matrix.rotate(90);
    this->content->setPixmap(this->content->pixmap()->transformed(matrix));
    qDebug()<<"旋转测试";
}

void SinglePhotowin::toback()
{
    emit backtophoto();
}
