#ifndef slic3r_PrinterWebView_hpp_
#define slic3r_PrinterWebView_hpp_


#include "wx/artprov.h"
#include "wx/cmdline.h"
#include "wx/notifmsg.h"
#include "wx/settings.h"
#include <wx/setup.h>
#include <wx/event.h>
#include <wx/webview.h>
#include <wx/string.h>

#if wxUSE_WEBVIEW_EDGE
#include "wx/msw/webview_edge.h"
#endif

#include "wx/webviewarchivehandler.h"
#include "wx/webviewfshandler.h"
#include "wx/numdlg.h"
#include "wx/infobar.h"
#include "wx/filesys.h"
#include "wx/fs_arc.h"
#include "wx/fs_mem.h"
#include "wx/stdpaths.h"
#include <wx/panel.h>
#include <wx/tbarbase.h>
#include "wx/textctrl.h"
#include <wx/timer.h>
#include <memory>
#include "Lazy.hpp"
#include "libslic3r/PrintConfig.hpp"


namespace Slic3r {
namespace GUI {

class PrinterWebViewHandler;


class PrinterWebView : public wxPanel, public LazyInstance<PrinterWebView> {
public:
    PrinterWebView(wxWindow *parent, bool agent_view = false);
    virtual ~PrinterWebView();

    void load_url(wxString& url, wxString apikey = "");
    void load_agent_url(const wxString& url);
    void clear_agent_page();
    void UpdateState();
    void OnClose(wxCloseEvent& evt);
    void OnError(wxWebViewEvent& evt);
    void OnLoaded(wxWebViewEvent& evt);
    void OnNewWindow(wxWebViewEvent& evt);
    void OnScriptMessage(wxWebViewEvent& evt);
    void reload();
    void update_mode();
    bool isSnapmakerPage();
    bool is_u1_device_page();
    bool Show(bool show = true) override;
    void sendMessage(const std::string& msg);
    wxWebView* get_browser() const { return m_browser; }

private:
    friend class PrinterWebViewHandler;

    void SendAPIKey();
    void create_browser();
    void reset_browser();

    wxWebView* m_browser;
    long m_zoomFactor;
    wxString m_apikey;
    bool m_apikey_sent{false};
    wxString m_url;
    wxString m_url_deferred;
    PrintHostType m_host_type{htOctoPrint};
    bool m_url_loaded{false};
    bool m_reset_on_show{false};
    // ORCA: host specific webview handler (Elegoo, ...). Null when the view shows the
    // Snapmaker flutter device page, which is driven through SSWCP instead.
    std::unique_ptr<PrinterWebViewHandler> m_handler;
    bool m_agent_view{false};
    bool m_agent_loading{false};
    bool m_agent_attempted{false};

    // DECLARE_EVENT_TABLE()
};

} // GUI
} // Slic3r

#endif /* slic3r_Tab_hpp_ */
