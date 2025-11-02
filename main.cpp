#include <QApplication>
#include <QPushButton>
#include <QVBoxLayout>
#include <QSlider>
#include <Qpixmap>
#include <QPaintEvent>
#include <Qpainter>

class ColorfulCircle : public QWidget
{
    QPixmap mCurrentCircle;
    QPixmap mRedCirclePixmap;
    QPixmap mYellowCirclePixmap;
    QPixmap mGreenCirclePixmap;

    Q_OBJECT
public:
    explicit ColorfulCircle(QWidget *parent = nullptr);
    void paintEvent(QPaintEvent *event) override;
    QSize minimumSizeHint() const override;
public slots:
    void setRed();
    void setGreen();
    void setYellow();
};

void ColorfulCircle::paintEvent(QPaintEvent *event)
{
    QPainter p(this);
    p.drawPixmap(event->rect(), mCurrentCircle);
}

ColorfulCircle::ColorfulCircle(QWidget *parent)
{
    setParent(parent);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    mRedCirclePixmap = QPixmap("..\\data\\red.png");
    mYellowCirclePixmap = QPixmap("..\\data\\yellow.png");
    mGreenCirclePixmap = QPixmap("..\\data\\green.png");
    mCurrentCircle = mGreenCirclePixmap;
    setGeometry(mCurrentCircle.rect());
//    setGeometry(0, 0, 150, 150);
}


void ColorfulCircle::setYellow() {
    mCurrentCircle = mYellowCirclePixmap;
    update();
}
void ColorfulCircle::setGreen() {
    mCurrentCircle = mGreenCirclePixmap;
    update();
}
void ColorfulCircle::setRed() {
    mCurrentCircle = mRedCirclePixmap;
    update();
}

QSize ColorfulCircle::minimumSizeHint() const
{
    return QSize(100, 100);
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QWidget *window = new QWidget;
    window->setFixedSize(200, 250);
    auto* layout = new QVBoxLayout(window);

    auto *circle = new ColorfulCircle(window);
    auto *slider = new QSlider(Qt::Horizontal, window);
    slider->setMinimum(0);
    slider->setMaximum(100);
//    slider->move(20, 190);

    layout->addWidget(circle);
    layout->addWidget(slider);

    QObject::connect(slider, &QSlider::valueChanged, [slider, circle](int newValue)
    {
        if (newValue >= 0 && newValue <= 33) circle->setGreen();
        else if (newValue > 33 && newValue <= 66) circle->setYellow() ;
        else if (newValue > 66 && newValue <= 100) circle->setRed() ;
    }
    );
    window->show();
    return QApplication::exec();
}


#include <main.moc>