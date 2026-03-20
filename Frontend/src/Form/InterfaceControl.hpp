#ifndef DTF_FORM_INTERFACECONTROL_HPP
#define DTF_FORM_INTERFACECONTROL_HPP

#include <QWidget>
#include "Request/Request.hpp"
#include <MG/Qt/Overlay.hpp>

namespace DTF {
namespace Form {

    namespace Ui {
    class InterfaceControl;
    }

    class InterfaceControl : public QWidget
    {
        Q_OBJECT

    public:
        explicit InterfaceControl(QWidget *parent = 0);
        ~InterfaceControl();

    private slots:
         void on_lstInterfaces_itemSelectionChanged();
        void on_pushButton_clicked();
        void onRequestFinished(Request::Request request);

        void on_txtTitle_textChanged(const QString &arg1);

        void on_toolButton_clicked();

        void on_btnSave_clicked();

        void on_btnRemove_clicked();

        void on_btnEdit_clicked();

        void on_lstInterfaces_doubleClicked(const QModelIndex &index);

    private:
        Ui::InterfaceControl *m_ui;

        void processInterfacesRequest(Request::Request &request);
        void sendInterfacesRequest();
        void sendInterfaceSavRequest();
        void sendInterfaceDelRequest();
        void sendInterfaceAddRequest();

        bool m_lockEdit = false;
        bool m_firstLoad = true;

        MG::Qt::Overlay m_overlay;
    };


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_INTERFACECONTROL_HPP
