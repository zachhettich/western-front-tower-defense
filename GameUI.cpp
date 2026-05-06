/**
 * @author Gurshaan Singh Deol, Zachary Alexander Hettich, Jalin Anthony Xavier Springer
 * @brief Implements the main wxWidgets user interface for the tower defence game.
 * This file has the interface of the game, the top bar,
 * side panel, tower cards, and the main game board. It connects player input
 * like tower selection, placement, selling, and wave control to the Level,wave,
 * game logic.
 */

#include <wx/wx.h>
#include <wx/dcbuffer.h>
#include <wx/font.h>
#include <wx/panel.h>
#include <wx/statline.h>
#include <wx/timer.h>
#include <wx/image.h>

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

#include "Level.hpp"
#include "Projectile.hpp"
#include "TowerCombat.hpp"

static const wxColour COL_BG_DARK    ("#1A1F14");
static const wxColour COL_BG_PANEL   ("#232B1C");
static const wxColour COL_BG_CARD    ("#2C361F");
static const wxColour COL_ACCENT     ("#7EB339");
static const wxColour COL_ACCENT2    ("#D4A017");
static const wxColour COL_TEXT_HI    ("#EEF0E5");
static const wxColour COL_TEXT_MID   ("#A8B090");
static const wxColour COL_TEXT_DIM   ("#5C6650");
static const wxColour COL_SELL       ("#C0392B");
static const wxColour COL_DIVIDER    ("#3A4530");

class SidePanelUI;
class GameCanvasUI;
class TowerCardUI;

/**
 * @brief Represents the tower type currently selected in the UI.
 * This is used by the side panel and game canvas to keep track of which
 * tower the player intends to place next. different towers have different abilities
 */
enum class TowerChoice {
    None,
    Gun,
    Cannon,
    LongRange,
    Tack
};

/**
 * @brief Defines custom wxWidgets IDs used throughout the UI.
 * These IDs are assigned to tower cards, action buttons, and the game timer
 * so events can be routed to the correct handlers.
 */
enum {
    ID_CARD_GUN = wxID_HIGHEST + 1,
    ID_CARD_CANNON,
    ID_CARD_LONG_RANGE,
    ID_CARD_TACK,
    ID_BTN_SELL,
    ID_BTN_START_WAVE,
    ID_TIMER_GAME
};

/**
 * @brief Shows a clickable tower card in the side panel.
 *
 * Displays the tower's name, cost, trait, and icon.
 * Also handles hover and selection visuals.
 */
class TowerCardUI : public wxPanel {
public:
    /**
     * @brief Creates a tower card.
     *
     * @param parent Parent window.
     * @param id Event ID for the card.
     * @param name Tower name.
     * @param shortDesc Short description.
     * @param trait Special trait text.
     * @param cost Tower cost.
     * @param iconLabel Small icon text.
     */
    TowerCardUI(wxWindow* parent,
                wxWindowID id,
                const wxString& name,
                const wxString& shortDesc,
                const wxString& trait,
                int cost,
                const wxString& iconLabel)
        : wxPanel(parent, id, wxDefaultPosition, wxSize(200, 110)),
          m_name(name),
          m_shortDesc(shortDesc),
          m_trait(trait),
          m_cost(cost),
          m_iconLabel(iconLabel) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetMinSize(wxSize(200, 110));
        SetCursor(wxCursor(wxCURSOR_HAND));

        Bind(wxEVT_PAINT, &TowerCardUI::OnPaint, this);
        Bind(wxEVT_ENTER_WINDOW, &TowerCardUI::OnMouseEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &TowerCardUI::OnMouseLeave, this);
        Bind(wxEVT_LEFT_DOWN, &TowerCardUI::OnClick, this);
    }

    /**
     * @brief Sets whether the card is currently selected.
     * Updating this state changes the card border and background so the player
     * gets immediate visual feedback in the side panel.
     * @param selected True if the card should appear selected.
     */
    void SetSelected(bool selected) {
        m_selected = selected;
        Refresh();
    }

private:
    wxString m_name;
    wxString m_shortDesc;
    wxString m_trait;
    wxString m_iconLabel;
    int m_cost {0};
    bool m_hovered {false};
    bool m_selected {false};

    /**
     * @brief Draws the entire tower card UI.
     * This includes the background panel, icon area, labels, cost badge,
     * hover state, and selected marker.
     */
    void OnPaint(wxPaintEvent&) {
        wxAutoBufferedPaintDC dc(this);
        wxRect r = GetClientRect();

        wxColour bg = m_selected ? wxColour("#3A4A20")
                                 : (m_hovered ? wxColour("#35412A") : COL_BG_CARD);
        wxColour border = m_selected ? COL_ACCENT
                                     : (m_hovered ? wxColour("#5A7030") : COL_DIVIDER);

        dc.SetBrush(wxBrush(bg));
        dc.SetPen(wxPen(border, m_selected ? 2 : 1));
        dc.DrawRoundedRectangle(r.Deflate(1), 4);

        dc.SetPen(wxPen(m_selected ? COL_ACCENT : COL_TEXT_DIM, m_selected ? 3 : 2));
        dc.DrawLine(3, 8, 3, r.height - 8);

        wxRect iconBox(10, 10, 52, 52);
        dc.SetBrush(wxBrush(wxColour("#1A1F14")));
        dc.SetPen(wxPen(border, 1));
        dc.DrawRoundedRectangle(iconBox, 4);

        dc.SetFont(wxFont(18, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.SetTextForeground(COL_ACCENT);
        wxSize ts = dc.GetTextExtent(m_iconLabel);
        dc.DrawText(m_iconLabel,
                    iconBox.x + (iconBox.width - ts.x) / 2,
                    iconBox.y + (iconBox.height - ts.y) / 2);

        int tx = iconBox.GetRight() + 10;

        dc.SetFont(wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.SetTextForeground(COL_TEXT_HI);
        dc.DrawText(m_name, tx, 12);

        dc.SetFont(wxFont(8, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
        dc.SetTextForeground(COL_TEXT_MID);
        dc.DrawText(m_shortDesc, tx, 30);

        dc.SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_ITALIC, wxFONTWEIGHT_NORMAL));
        dc.SetTextForeground(COL_ACCENT);
        dc.DrawText(wxString("TRAIT: ") + m_trait, tx, 46);

        wxString costStr = wxString::Format("$ %d", m_cost);
        dc.SetFont(wxFont(9, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.SetTextForeground(COL_ACCENT2);
        wxSize cs = dc.GetTextExtent(costStr);
        int badgeX = r.width - cs.x - 10;
        int badgeY = r.height - cs.y - 8;
        dc.SetBrush(wxBrush(wxColour("#1A1F14")));
        dc.SetPen(wxPen(COL_ACCENT2, 1));
        dc.DrawRoundedRectangle(badgeX - 5, badgeY - 3, cs.x + 10, cs.y + 6, 3);
        dc.DrawText(costStr, badgeX, badgeY);

        if (m_selected) {
            dc.SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
            dc.SetTextForeground(COL_BG_DARK);
            wxString selStr = "SELECTED";
            wxSize ss = dc.GetTextExtent(selStr);
            int sx = tx;
            int sy = r.height - ss.y - 8;
            dc.SetBrush(wxBrush(COL_ACCENT));
            dc.SetPen(*wxTRANSPARENT_PEN);
            dc.DrawRoundedRectangle(sx - 3, sy - 2, ss.x + 6, ss.y + 4, 2);
            dc.DrawText(selStr, sx, sy);
        }
    }

    /**
     * @brief Handles the mouse entering the card area.
     * This enables the hover style so the player gets a visual of
     * the pointer moving over the card.
     */
    void OnMouseEnter(wxMouseEvent&) {
        m_hovered = true;
        Refresh();
    }

    /**
     * @brief Handles the mouse leaving the card area
     * This clears the hover state and redraws the card normally.
     */
    void OnMouseLeave(wxMouseEvent&) {
        m_hovered = false;
        Refresh();
    }

    /**
     * @brief Forwards a mouse click as an event.
     * This allows the parent panel to handle tower card clicks in the same
     * way as standard button event
     * @param e The mouse click.
     */
    void OnClick(wxMouseEvent& e) {
        wxCommandEvent evt(wxEVT_BUTTON, GetId());
        evt.SetEventObject(this);
        ProcessEvent(evt);
        e.Skip();
    }
};

/**
 * @brief Displays the right side control and information panel
 * The side panel shows the player's money, wave, and HP values, as well as
 * the tower cards and sell button used during gameplay.
 */
class SidePanelUI : public wxPanel {
public:
    /**
     * @brief Constructs the side panel and builds its controls.
     * @param parent Parent window that owns the panel.
     */
    explicit SidePanelUI(wxWindow* parent)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(250, -1)) {
        SetBackgroundColour(COL_BG_PANEL);
        SetMinSize(wxSize(250, -1));
        BuildUI();
    }

    /**
     * @brief Updates the displayed player money value.
     * @param v The new money amount.
     */
    void SetMoney(int v) {
        m_money = v;
        RefreshStats();
    }

    /**
     * @brief Updates the displayed wave number.
     * @param v The current wave number.
     */
    void SetWave(int v) {
        m_wave = v;
        RefreshStats();
    }

    /**
     * @brief Updates the displayed player HP value.
     * @param v The current player health.
     */
    void SetHP(int v) {
        m_playerHP = v;
        RefreshStats();
    }

    /**
     * @brief Enables or disables the sell button and updates its label.
     * This is used when the player selects or deselects a placed tower.
     * @param enabled True if the button should be clickable.
     * @param label Label text to show on the button.
     */
    void SetSellEnabled(bool enabled, const wxString& label = "SELL TOWER [refund]") {
        if (m_btnSell) {
            m_btnSell->Enable(enabled);
            m_btnSell->SetLabel(label);
        }
    }

    /**
     * @brief Clears the selected state on all tower cards.
     * This is typically called after a tower has been placed or when build
     * mode is cancelled.
     */
    void ClearTowerSelection() {
        if (m_cardGun) m_cardGun->SetSelected(false);
        if (m_cardCannon) m_cardCannon->SetSelected(false);
        if (m_cardLongRange) m_cardLongRange->SetSelected(false);
        if (m_cardTack) m_cardTack->SetSelected(false);
    }

private:
    int m_money {650};
    int m_wave {1};
    int m_playerHP {20};

    wxStaticText* m_lblMoney {nullptr};
    wxStaticText* m_lblWave {nullptr};
    wxStaticText* m_lblHP {nullptr};

    TowerCardUI* m_cardGun {nullptr};
    TowerCardUI* m_cardCannon {nullptr};
    TowerCardUI* m_cardLongRange {nullptr};
    TowerCardUI* m_cardTack {nullptr};

    wxButton* m_btnSell {nullptr};

    /**
     * @brief Builds all controls contained in the side panel.
     * This includes the title area, stat boxes, tower cards, sell button,
     * and version text at the bottom.
     */
    void BuildUI() {
        auto* root = new wxBoxSizer(wxVERTICAL);
        root->AddSpacer(10);

        auto* header = new wxPanel(this, wxID_ANY);
        header->SetBackgroundColour(COL_BG_DARK);
        {
            auto* hs = new wxBoxSizer(wxVERTICAL);
            auto* title = new wxStaticText(header, wxID_ANY, "COMMAND HQ");
            title->SetForegroundColour(COL_ACCENT);
            title->SetFont(wxFont(13, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

            auto* sub = new wxStaticText(header, wxID_ANY, "TOWER DEFENCE");
            sub->SetForegroundColour(COL_TEXT_DIM);
            sub->SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

            hs->AddSpacer(8);
            hs->Add(title, 0, wxALIGN_CENTER);
            hs->Add(sub, 0, wxALIGN_CENTER);
            hs->AddSpacer(8);
            header->SetSizer(hs);
        }
        root->Add(header, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(8);

        auto* statsPanel = new wxPanel(this, wxID_ANY);
        statsPanel->SetBackgroundColour(COL_BG_DARK);
        {
            auto* gs = new wxGridSizer(1, 3, 0, 1);
            gs->Add(MakeStatBox(statsPanel, "FUNDS", "$650", &m_lblMoney), 1, wxEXPAND);
            gs->Add(MakeStatBox(statsPanel, "WAVE", "1", &m_lblWave), 1, wxEXPAND);
            gs->Add(MakeStatBox(statsPanel, "HP", "20", &m_lblHP), 1, wxEXPAND);
            statsPanel->SetSizer(gs);
        }
        root->Add(statsPanel, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(10);

        root->Add(MakeSectionLabel("DEPLOY TROOPS"), 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(6);

        m_cardGun = new TowerCardUI(this, ID_CARD_GUN,
                                    "GUNNER", "Rapid single target tower", "Armour Piercing", 100, "G");
        m_cardCannon = new TowerCardUI(this, ID_CARD_CANNON,
                                       "CANNON", "Heavy splash damage tower", "Explosive Shells", 180, "C");
        m_cardLongRange = new TowerCardUI(this, ID_CARD_LONG_RANGE,
                                          "CROSSBOW", "Very long range shot tower", "Sniper Reach", 260, "LR");
        m_cardTack = new TowerCardUI(this, ID_CARD_TACK,
                                     "PIERCING SAW", "Short range piercing burst tower", "8-Way Pierce", 160, "PS");

        root->Add(m_cardGun, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(6);
        root->Add(m_cardCannon, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(6);
        root->Add(m_cardLongRange, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(6);
        root->Add(m_cardTack, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(10);

        Bind(wxEVT_BUTTON, &SidePanelUI::OnTowerCardClick, this, ID_CARD_GUN);
        Bind(wxEVT_BUTTON, &SidePanelUI::OnTowerCardClick, this, ID_CARD_CANNON);
        Bind(wxEVT_BUTTON, &SidePanelUI::OnTowerCardClick, this, ID_CARD_LONG_RANGE);
        Bind(wxEVT_BUTTON, &SidePanelUI::OnTowerCardClick, this, ID_CARD_TACK);

        root->Add(MakeDivider(), 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(8);

        m_btnSell = new wxButton(this, ID_BTN_SELL, "SELL TOWER [refund]", wxDefaultPosition, wxSize(-1, 32));
        m_btnSell->SetBackgroundColour(COL_SELL);
        m_btnSell->SetForegroundColour(COL_TEXT_HI);
        m_btnSell->SetFont(wxFont(8, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        m_btnSell->Enable(false);
        root->Add(m_btnSell, 0, wxEXPAND | wxLEFT | wxRIGHT, 8);
        root->AddSpacer(10);

        auto* ver = new wxStaticText(this, wxID_ANY, "v0.3 - towers + enemy sprites");
        ver->SetForegroundColour(COL_TEXT_DIM);
        ver->SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));
        root->AddStretchSpacer();
        root->Add(ver, 0, wxALIGN_CENTER | wxBOTTOM, 8);

        SetSizer(root);
        Layout();
    }

    /**
     * @brief Creates a small stat display box for the side panel.
     * This is used for money, wave number, and HP.
     * @param parent Parent window that owns the box.
     * @param label Small label shown above the value.
     * @param initVal Initial text shown as the value.
     * @param outPtr Optional output pointer used to store the created value label.
     * @return Pointer to the created stat panel.
     */
    wxPanel* MakeStatBox(wxWindow* parent, const wxString& label, const wxString& initVal, wxStaticText** outPtr) {
        auto* box = new wxPanel(parent, wxID_ANY);
        box->SetBackgroundColour(COL_BG_CARD);
        auto* bs = new wxBoxSizer(wxVERTICAL);

        auto* lbl = new wxStaticText(box, wxID_ANY, label);
        lbl->SetForegroundColour(COL_TEXT_DIM);
        lbl->SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL));

        auto* val = new wxStaticText(box, wxID_ANY, initVal, wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER);
        val->SetForegroundColour(COL_ACCENT);
        val->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));

        if (outPtr) {
            *outPtr = val;
        }

        bs->AddSpacer(5);
        bs->Add(lbl, 0, wxALIGN_CENTER);
        bs->Add(val, 0, wxALIGN_CENTER);
        bs->AddSpacer(5);
        box->SetSizer(bs);
        return box;
    }

    /**
     * @brief Creates a small section label for the side panel.
     * @param text The label text to display.
     * @return Pointer to the created label.
     */
    wxStaticText* MakeSectionLabel(const wxString& text) {
        auto* lbl = new wxStaticText(this, wxID_ANY, text);
        lbl->SetForegroundColour(COL_TEXT_DIM);
        lbl->SetFont(wxFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        return lbl;
    }

    /**
     * @brief Creates a divider line used between side panel sections.
     * @return Pointer to the created divider line.
     */
    wxStaticLine* MakeDivider() {
        auto* line = new wxStaticLine(this, wxID_ANY);
        line->SetBackgroundColour(COL_DIVIDER);
        return line;
    }

    /**
     * @brief Handles clicks on tower cards.
     * Only one tower card is shown as selected at a time, so this method
     * clears the others before highlighting the clicked one.
     * @param e The button event triggered by a tower card.
     */
    void OnTowerCardClick(wxCommandEvent& e) {
        ClearTowerSelection();

        switch (e.GetId()) {
            case ID_CARD_GUN:        m_cardGun->SetSelected(true); break;
            case ID_CARD_CANNON:     m_cardCannon->SetSelected(true); break;
            case ID_CARD_LONG_RANGE: m_cardLongRange->SetSelected(true); break;
            case ID_CARD_TACK:       m_cardTack->SetSelected(true); break;
            default: break;
        }

        e.Skip();
    }

    /**
     * @brief Refreshes the displayed money, wave, and HP values
     * This is called whenever the visible player stats need to match the
     * current game state.
     */
    void RefreshStats() {
        if (m_lblMoney) m_lblMoney->SetLabel(wxString::Format("$%d", m_money));
        if (m_lblWave)  m_lblWave->SetLabel(wxString::Format("%d", m_wave));
        if (m_lblHP)    m_lblHP->SetLabel(wxString::Format("%d", m_playerHP));
        Layout();
    }
};

/**
 * @brief Draws the main game board and handles board interaction
 * The game canvas is responsible for rendering the map, towers, enemies,
 * projectiles, explosions, and range indicators. It also processes mouse
 * input and advances the game state on a timer.
 */
class GameCanvasUI : public wxPanel {
public:
    /**
     * @brief Constructs the game canvas and starts the update timer
     * @param parent Parent window that owns the canvas.
     */
    explicit GameCanvasUI(wxWindow* parent)
        : wxPanel(parent, wxID_ANY),
          m_timer(this, ID_TIMER_GAME) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetMinSize(wxSize(640, 480));

        m_level.init();

        LoadTowerImages();
        LoadEnemyImages();

        Bind(wxEVT_PAINT, &GameCanvasUI::OnPaint, this);
        Bind(wxEVT_LEFT_DOWN, &GameCanvasUI::OnLeftClick, this);
        Bind(wxEVT_TIMER, &GameCanvasUI::OnTimer, this, ID_TIMER_GAME);

        m_timer.Start(16);
    }

    /**
     * @brief Attaches the side panel to the canvas
     * Once attached, the canvas can keep the side panel synced with the game
     * state and current tower selection
     * @param sidePanel Pointer to the side panel UI.
     */
    void AttachSidePanel(SidePanelUI* sidePanel) {
        m_sidePanel = sidePanel;
        SyncSidePanel();
        UpdateSellButton();
    }

    /**
     * @brief Sets the currently selected tower build option
     * If the player enters build mode, any currently selected placed tower is
     * cleared so the UI stays consistent
     * @param choice The tower type chosen from the side panel
     */
    void SetBuildSelection(TowerChoice choice) {
        m_buildSelection = choice;
        if (choice != TowerChoice::None) {
            m_level.clearSelectedTower();
        }
        UpdateSellButton();
        Refresh();
    }

    /**
     * @brief Starts the next wave through the Level system
     */
    void StartWave() {
        m_level.startWave();
        Refresh();
    }

    /**
     * @brief Sells the currently selected tower if one is selected
     * After a successful sale, the side panel and board are refreshed so the
     * refund and tower removal are shown immediately
     */
    void SellSelectedTower() {
        if (m_level.sellSelectedTower()) {
            SyncSidePanel();
            UpdateSellButton();
            Refresh();
        }
    }

private:
    static constexpr int MIN_CELL_SIZE = 32;

    Level m_level;
    TowerChoice m_buildSelection {TowerChoice::None};
    SidePanelUI* m_sidePanel {nullptr};
    wxTimer m_timer;
    float m_gameSpeed {1.0f};

    wxBitmap m_gunBmp;
    wxBitmap m_cannonBmp;
    wxBitmap m_longRangeBmp;
    wxBitmap m_tackBmp;

    wxBitmap m_basicWalkerBmp;
    wxBitmap m_fastWalkerBmp;
    wxBitmap m_armouredWalkerBmp;
    wxBitmap m_tankBmp;

    /**
     * @brief Converts a UI tower choice into the matching gameplay tower type.
     * @param choice The tower choice currently selected in the UI
     * @return The corresponding gameplay tower type.
     */
    static td::TowerType ToTowerType(TowerChoice choice) {
        switch (choice) {
            case TowerChoice::Gun:       return td::TowerType::Gun;
            case TowerChoice::Cannon:    return td::TowerType::Cannon;
            case TowerChoice::LongRange: return td::TowerType::LongRange;
            case TowerChoice::Tack:      return td::TowerType::Tack;
            default:                     return td::TowerType::Gun;
        }
    }

    /**
     * @brief Computes the current size of a single board cell.
     * The cell size scales with the window so the board remains visible and
     * usable at different canvas sizes.
     *
     * @return The cell size in pixels.
     */
    int GetCellSize() const {
        const wxRect r = GetClientRect();
        int cellW = r.width / Level::GRID_COLS;
        int cellH = r.height / Level::GRID_ROWS;
        int cell = std::min(cellW, cellH);
        return std::max(cell, MIN_CELL_SIZE);
    }

    /**
     * @brief Computes the screen rectangle occupied by the board.
     * The board is centered inside the canvas based on the current cell size.
     * @return Rectangle representing the board area on screen.
     */
    wxRect GetBoardRect() const {
        const wxRect client = GetClientRect();
        const int cell = GetCellSize();
        const int boardWidth = Level::GRID_COLS * cell;
        const int boardHeight = Level::GRID_ROWS * cell;
        const int offsetX = (client.width - boardWidth) / 2;
        const int offsetY = (client.height - boardHeight) / 2;
        return wxRect(offsetX, offsetY, boardWidth, boardHeight);
    }

    void LoadTowerImages() {
        wxImage img;

        if (img.LoadFile("assets/Gunner.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(Level::BASE_CELL_SIZE - 4, Level::BASE_CELL_SIZE - 4, wxIMAGE_QUALITY_HIGH);
            m_gunBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Cannon.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(Level::BASE_CELL_SIZE - 4, Level::BASE_CELL_SIZE - 4, wxIMAGE_QUALITY_HIGH);
            m_cannonBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Crossbow.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(Level::BASE_CELL_SIZE - 4, Level::BASE_CELL_SIZE - 4, wxIMAGE_QUALITY_HIGH);
            m_longRangeBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Saw Attacking.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(Level::BASE_CELL_SIZE - 4, Level::BASE_CELL_SIZE - 4, wxIMAGE_QUALITY_HIGH);
            m_tackBmp = wxBitmap(img);
        }
    }

    void LoadEnemyImages() {
        wxImage img;
        const int enemySize = static_cast<int>(Level::BASE_CELL_SIZE * 1.35);

        if (img.LoadFile("assets/Basic Walker.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(enemySize, enemySize, wxIMAGE_QUALITY_HIGH);
            m_basicWalkerBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Fast Walker.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(enemySize, enemySize, wxIMAGE_QUALITY_HIGH);
            m_fastWalkerBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Armoured Walker.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(enemySize, enemySize, wxIMAGE_QUALITY_HIGH);
            m_armouredWalkerBmp = wxBitmap(img);
        }

        if (img.LoadFile("assets/Tank.png", wxBITMAP_TYPE_PNG)) {
            img.Rescale(static_cast<int>(Level::BASE_CELL_SIZE * 1.9f),
                        static_cast<int>(Level::BASE_CELL_SIZE * 1.35f),
                        wxIMAGE_QUALITY_HIGH);
            m_tankBmp = wxBitmap(img);
        }
    }

    /**
     * @brief Returns the scale factor between board cells and world space.
     *
     * This is used to translate positions and sizes from gameplay coordinates
     * into screen coordinates.
     * @return Scale factor from world units to screen units.
     */
    float GetScale() const {
        return static_cast<float>(GetCellSize()) / Level::BASE_CELL_SIZE;
    }

    /**
     * @brief Converts a gameplay world position into a screen coordinate
     * @param pos World position to convert.
     * @return Screen coordinate relative to the canvas.
     */
    wxPoint WorldToScreen(const td::Vec2& pos) const {
        const wxRect board = GetBoardRect();
        const float scale = GetScale();

        return wxPoint(
            board.x + static_cast<int>(std::lround(pos.x * scale)),
            board.y + static_cast<int>(std::lround(pos.y * scale))
        );
    }

    /**
     * @brief Converts a mouse position into a board row and column
     *
     * @param mouseX Mouse x-coordinate in screen space.
     * @param mouseY Mouse y-coordinate in screen space
     * @param outRow Output row index.
     * @param outCol Output column index.
     * @return True if the mouse position is inside the board
     */
    bool ScreenToGrid(int mouseX, int mouseY, int& outRow, int& outCol) const {
        const wxRect board = GetBoardRect();
        if (!board.Contains(mouseX, mouseY)) {
            return false;
        }

        const int cell = GetCellSize();
        outCol = (mouseX - board.x) / cell;
        outRow = (mouseY - board.y) / cell;

        return outCol >= 0 && outCol < Level::GRID_COLS && outRow >= 0 && outRow < Level::GRID_ROWS;
    }

    /**
     * @brief Synchronizes the side panel with the current Level state
     *
     * This updates the displayed money, wave number and HP values
     */
    void SyncSidePanel() {
        if (!m_sidePanel) {
            return;
        }

        m_sidePanel->SetMoney(m_level.getMoney());
        m_sidePanel->SetWave(m_level.getWaveNumber());
        m_sidePanel->SetHP(m_level.getHp());
    }

    /**
     * @brief Returns a readable UI name for a tower type
     *
     * @param type Tower type to convert
     * @return Human-readable name for the tower
     */
    wxString TowerTypeName(td::TowerType type) const {
        switch (type) {
            case td::TowerType::Gun:       return "GUN TOWER";
            case td::TowerType::Cannon:    return "CANNON TOWER";
            case td::TowerType::LongRange: return "LONG RANGE";
            case td::TowerType::Tack:      return "TACK TOWER";
        }
        return "TOWER";
    }

    /**
     * @brief Updates the sell button based on the currently selected tower
     *
     * If no tower is selected the button is disabled. Otherwise, the button
     * is enabled and shows the correct refund value
     */
    void UpdateSellButton() {
        if (!m_sidePanel) {
            return;
        }

        if (!m_level.hasSelectedTower()) {
            m_sidePanel->SetSellEnabled(false);
            return;
        }

        const td::Tower* tower = m_level.getSelectedTower();
        m_sidePanel->SetSellEnabled(
            true,
            wxString::Format("SELL %s [$%d refund]",
                             TowerTypeName(tower->getType()),
                             m_level.getSelectedTowerRefund()));
    }

    /**
     * @brief Clears the active build selection and resets the side panel UI
     * This is typically called after a successful placement or when switching
     * from placement mode back to normal selection.
     */
    void ClearBuildSelectionUI() {
        m_buildSelection = TowerChoice::None;
        if (m_sidePanel) {
            m_sidePanel->ClearTowerSelection();
        }
    }

    /**
     * @brief Handles left click input on the game board.
     *
     * Clicking can either select an existing tower or place a new one,
     * depending on the current build mode
     *
     * @param e The mouse click event.
     */
    void OnLeftClick(wxMouseEvent& e) {
        int row = 0;
        int col = 0;
        if (!ScreenToGrid(e.GetX(), e.GetY(), row, col)) {
            return;
        }

        if (m_level.selectTowerAt(row, col)) {
            ClearBuildSelectionUI();
            UpdateSellButton();
            Refresh();
            return;
        }

        m_level.clearSelectedTower();
        UpdateSellButton();

        if (m_buildSelection == TowerChoice::None) {
            Refresh();
            return;
        }

        if (!m_level.placeTower(row, col, ToTowerType(m_buildSelection))) {
            wxBell();
            Refresh();
            return;
        }

        ClearBuildSelectionUI();
        SyncSidePanel();
        UpdateSellButton();
        Refresh();
    }

    /**
     * @brief Handles the main game timer update.
     * This advances the gameplay simulation, refreshes the side panel values,
     * and redraws the canvas.
     * @param event The timer event generated every frame.
     */
    void OnTimer(wxTimerEvent&) {
        if (!m_level.isGameOver()) {
            m_level.update(0.016f * m_gameSpeed);
        }

        SyncSidePanel();
        UpdateSellButton();
        Refresh();
    }

    /**
     * @brief Draws a placed tower on the board.
     * The tower color and label depend on its tower type, and the border
     * changes if the tower is currently selected.
     * @param dc Device context used for drawing.
     * @param placedTower Tower placement data from the level
     * @param selected True if this tower is currently selected
     */
    void DrawTower(wxDC& dc, const Level::PlacedTower& placedTower, bool selected) {
        const wxRect board = GetBoardRect();
        const int cell = GetCellSize();
        const int x = board.x + placedTower.col * cell;
        const int y = board.y + placedTower.row * cell;

        wxRect cellRect(x + 2, y + 2, cell - 4, cell - 4);
        const td::TowerType towerType = placedTower.tower->getType();

        const wxBitmap* bmp = nullptr;

        switch (towerType) {
            case td::TowerType::Gun:
                bmp = &m_gunBmp;
                break;
            case td::TowerType::Cannon:
                bmp = &m_cannonBmp;
                break;
            case td::TowerType::LongRange:
                bmp = &m_longRangeBmp;
                break;
            case td::TowerType::Tack:
                bmp = &m_tackBmp;
                break;
        }

        wxColour border = selected ? wxColour("#F5E663") : wxColour("#0F140B");
        dc.SetPen(wxPen(border, selected ? 3 : 1));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawRoundedRectangle(cellRect, 6);

        if (bmp && bmp->IsOk()) {
            dc.DrawBitmap(*bmp, cellRect.x, cellRect.y, true);
        } else {
            dc.SetBrush(wxBrush(wxColour("#4FAF50")));
            dc.SetPen(wxPen(border, selected ? 3 : 1));
            dc.DrawRoundedRectangle(cellRect, 6);
        }
    }

    /**
     * @brief Draws the range circle for the currently selected tower
     *
     * This gives the player a visual preview of the selected tower's attack
     * range on the board.
     *
     * @param dc Device context used for drawing
     */
    void DrawSelectedTowerRange(wxDC& dc) {
        const td::Tower* selectedTower = m_level.getSelectedTower();
        if (!selectedTower) {
            return;
        }

        const wxPoint center = WorldToScreen(selectedTower->getPosition());
        const int radius = static_cast<int>(std::lround(selectedTower->getRange() * GetScale()));

        dc.SetBrush(wxBrush(wxColour(255, 255, 255, 28)));
        dc.SetPen(wxPen(wxColour(255, 255, 255, 110), 2));
        dc.DrawCircle(center.x, center.y, radius);
    }

    /**
     * @brief Draws a projectile currently active in the world.
     *
     * Different projectile types use different colors and sizes to make them
     * easier to distinguish visually
     * @param dc Device context used for drawing.
     * @param projectile The projectile to draw
     */
    void DrawProjectile(wxDC& dc, const std::shared_ptr<td::Projectile>& projectile) {
        if (!projectile) {
            return;
        }

        const wxPoint p = WorldToScreen(projectile->getPosition());

        wxColour fill;
        int radius = 4;

        switch (projectile->getType()) {
            case td::ProjectileType::Gun:
                fill = wxColour("#F2F2F2");
                radius = 4;
                break;
            case td::ProjectileType::Cannon:
                fill = wxColour("#FFB347");
                radius = 6;
                break;
            case td::ProjectileType::LongRange:
                fill = wxColour("#8FD3FF");
                radius = 4;
                break;
            case td::ProjectileType::Piercing:
                fill = wxColour("#FF6B9A");
                radius = 4;
                break;
        }

        dc.SetBrush(wxBrush(fill));
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.DrawCircle(p.x, p.y, radius);
    }

    /**
     * @brief Draws an explosion effect on the board
     * @param dc Device context used for drawing
     * @param explosion Explosion effect data to render
     */
    void DrawExplosion(wxDC& dc, const td::ExplosionEffect& explosion) {
        const wxPoint center = WorldToScreen(explosion.position);
        const int radius = static_cast<int>(std::lround(explosion.radius * GetScale()));

        dc.SetBrush(wxBrush(wxColour(255, 180, 60, 50)));
        dc.SetPen(wxPen(wxColour(255, 220, 140, 180), 2));
        dc.DrawCircle(center.x, center.y, radius);
    }

    /**
     * @brief it draws an enemy currently active on the board
     * Enemy sprite depends on its type. Falls back to circles if image load fails.
     * @param dc Device context used for drawing.
     * @param enemy The enemy to draw.
     */
    void DrawEnemy(wxDC& dc, const std::shared_ptr<td::Enemy>& enemy) {
        if (!enemy) {
            return;
        }

        const wxPoint p = WorldToScreen(enemy->getPosition());
        const float scale = GetScale();

        const wxBitmap* bmp = nullptr;

        switch (enemy->getType()) {
            case td::EnemyType::Soldier:
                bmp = &m_basicWalkerBmp;
                break;
            case td::EnemyType::FastWalker:
                bmp = &m_fastWalkerBmp;
                break;
            case td::EnemyType::ArmouredWalker:
                bmp = &m_armouredWalkerBmp;
                break;
            case td::EnemyType::Tank:
                bmp = &m_tankBmp;
                break;
        }

        if (bmp && bmp->IsOk()) {
            const int drawW = static_cast<int>(std::lround(bmp->GetWidth() * scale));
            const int drawH = static_cast<int>(std::lround(bmp->GetHeight() * scale));

            wxImage scaled = bmp->ConvertToImage();
            scaled.Rescale(drawW, drawH, wxIMAGE_QUALITY_NEAREST);
            wxBitmap scaledBmp(scaled);

            dc.DrawBitmap(scaledBmp, p.x - drawW / 2, p.y - drawH / 2, true);
            return;
        }

        const int radius = std::max(6, GetCellSize() / 4);
        const wxColour fill = (enemy->getType() == td::EnemyType::Soldier)
                                  ? wxColour("#D9C27A")
                                  : wxColour("#B85C38");

        dc.SetBrush(wxBrush(fill));
        dc.SetPen(wxPen(wxColour("#111111"), 1));
        dc.DrawCircle(p.x, p.y, radius);
    }

    /**
     * @brief it draws the full game board and all visible gameplay objects.
     * This includes the map tiles, selected tower range, placed towers
     * explosions, projectiles, enemies, and game over text when needed
     * @param event The paint for the canvas
     */
    void OnPaint(wxPaintEvent&) {
        wxAutoBufferedPaintDC dc(this);
        dc.SetBackground(wxBrush(COL_BG_DARK));
        dc.Clear();

        const wxRect board = GetBoardRect();
        const int cell = GetCellSize();

        for (int row = 0; row < Level::GRID_ROWS; ++row) {
            for (int col = 0; col < Level::GRID_COLS; ++col) {
                const bool isPath = m_level.isPathTile(row, col);
                const wxColour fill = isPath ? wxColour("#3D3018") : wxColour("#1E2618");
                const int x = board.x + col * cell;
                const int y = board.y + row * cell;

                dc.SetBrush(wxBrush(fill));
                dc.SetPen((m_buildSelection != TowerChoice::None)
                              ? wxPen(wxColour("#2A3020"), 1)
                              : *wxTRANSPARENT_PEN);
                dc.DrawRectangle(x, y, cell, cell);
            }
        }

        DrawSelectedTowerRange(dc);

        const td::Tower* selectedTower = m_level.getSelectedTower();
        for (const auto& placedTower : m_level.getPlacedTowers()) {
            DrawTower(dc, placedTower, selectedTower == placedTower.tower.get());
        }

        for (const auto& explosion : m_level.getExplosions()) {
            DrawExplosion(dc, explosion);
        }

        for (const auto& projectile : m_level.getProjectiles()) {
            DrawProjectile(dc, projectile);
        }

        for (const auto& enemy : m_level.getEnemies()) {
            DrawEnemy(dc, enemy);
        }

        if (m_level.isGameOver()) {
            if (m_level.getHp() <= 0) {
                dc.SetBrush(wxBrush(wxColour(0, 0, 0, 180)));
                dc.SetPen(*wxTRANSPARENT_PEN);
                dc.DrawRectangle(board.x, board.y, board.width, board.height);

                dc.SetTextForeground(wxColour("#E74C3C"));
                dc.SetFont(wxFont(36, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
                wxString msg = "GAME OVER";
                wxSize s = dc.GetTextExtent(msg);
                dc.DrawText(msg,
                            board.x + (board.width - s.x) / 2,
                            board.y + (board.height - s.y) / 2 - 20);
            } else {
                dc.SetBrush(wxBrush(wxColour(0, 0, 0, 180)));
                dc.SetPen(*wxTRANSPARENT_PEN);
                dc.DrawRectangle(board.x, board.y, board.width, board.height);

                dc.SetTextForeground(COL_ACCENT2);
                dc.SetFont(wxFont(36, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
                wxString msg = "VICTORY";
                wxSize s = dc.GetTextExtent(msg);
                dc.DrawText(msg,
                            board.x + (board.width - s.x) / 2,
                            board.y + (board.height - s.y) / 2 - 20);

                dc.SetTextForeground(wxColour("#FFFFFF"));
                dc.SetFont(wxFont(18, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
                wxString subMsg = "YOU WIN!";
                wxSize subS = dc.GetTextExtent(subMsg);
                dc.DrawText(subMsg,
                            board.x + (board.width - subS.x) / 2,
                            board.y + (board.height - subS.y) / 2 + 30);
            }
        }
    }
};

/**
 * @brief Displays the top control bar of the game window.
 * The top bar contains the game title and top level action buttons such as
 * Start Wave and Quit
 */
class TopBarUI : public wxPanel {
public:
    /**
     * @brief Constructs the top bar and its controls.
     *
     * @param parent Parent window that owns the bar
     */
    explicit TopBarUI(wxWindow* parent)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(-1, 40)) {
        SetBackgroundColour(COL_BG_DARK);
        SetMinSize(wxSize(-1, 40));

        auto* sizer = new wxBoxSizer(wxHORIZONTAL);
        sizer->AddSpacer(12);

        auto* title = new wxStaticText(this, wxID_ANY, "WESTERN FRONT");
        title->SetForegroundColour(COL_ACCENT);
        title->SetFont(wxFont(11, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        sizer->Add(title, 0, wxALIGN_CENTER_VERTICAL);
        sizer->AddStretchSpacer();

        auto* startBtn = new wxButton(this, ID_BTN_START_WAVE, "START WAVE", wxDefaultPosition, wxSize(-1, 26));
        startBtn->SetBackgroundColour(wxColour("#2E5A1C"));
        startBtn->SetForegroundColour(COL_TEXT_HI);
        startBtn->SetFont(wxFont(8, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        sizer->Add(startBtn, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 6);

        auto* quitBtn = new wxButton(this, wxID_EXIT, "QUIT", wxDefaultPosition, wxSize(-1, 26));
        quitBtn->SetBackgroundColour(wxColour("#5C1A1A"));
        quitBtn->SetForegroundColour(COL_TEXT_HI);
        quitBtn->SetFont(wxFont(8, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        sizer->Add(quitBtn, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 12);

        SetSizer(sizer);
    }
};

/**
 * @brief Main application window for the tower defence game.
 * This frame owns the top bar, the main game canvas, and the side panel.
 * It also binds high level UI events to the appropriate canvas actions.
 */

    /**
     * @brief Constructs the main game window and binds UI events
     */
// ========================= HOME + GAME FRAMES =========================

class GameFrame : public wxFrame
{
public:
    GameFrame()
        : wxFrame(nullptr,
                  wxID_ANY,
                  "Western Front",
                  wxDefaultPosition,
                  wxSize(1020, 760),
                  wxDEFAULT_FRAME_STYLE)
    {
        SetBackgroundColour(COL_BG_DARK);
        SetMinSize(wxSize(900, 700));

        auto* rootV = new wxBoxSizer(wxVERTICAL);
        rootV->Add(new TopBarUI(this), 0, wxEXPAND);
        rootV->Add(new wxStaticLine(this, wxID_ANY), 0, wxEXPAND);

        auto* bodyH = new wxBoxSizer(wxHORIZONTAL);

        m_canvas = new GameCanvasUI(this);
        bodyH->Add(m_canvas, 1, wxEXPAND);

        auto* sep = new wxPanel(this, wxID_ANY, wxDefaultPosition, wxSize(1, -1));
        sep->SetBackgroundColour(COL_DIVIDER);
        bodyH->Add(sep, 0, wxEXPAND);

        m_sidePanel = new SidePanelUI(this);
        bodyH->Add(m_sidePanel, 0, wxEXPAND);

        rootV->Add(bodyH, 1, wxEXPAND);
        SetSizer(rootV);
        Centre();

        m_canvas->AttachSidePanel(m_sidePanel);

        Bind(wxEVT_BUTTON, &GameFrame::OnGunSelected, this, ID_CARD_GUN);
        Bind(wxEVT_BUTTON, &GameFrame::OnCannonSelected, this, ID_CARD_CANNON);
        Bind(wxEVT_BUTTON, &GameFrame::OnLongRangeSelected, this, ID_CARD_LONG_RANGE);
        Bind(wxEVT_BUTTON, &GameFrame::OnTackSelected, this, ID_CARD_TACK);
        Bind(wxEVT_BUTTON, &GameFrame::OnSellTower, this, ID_BTN_SELL);
        Bind(wxEVT_BUTTON, &GameFrame::OnStartWave, this, ID_BTN_START_WAVE);
        Bind(wxEVT_BUTTON, &GameFrame::OnQuit, this, wxID_EXIT);
    }

private:
    GameCanvasUI* m_canvas {nullptr};
    SidePanelUI* m_sidePanel {nullptr};

    void OnGunSelected(wxCommandEvent&) {
        if (m_canvas) m_canvas->SetBuildSelection(TowerChoice::Gun);
    }

    void OnCannonSelected(wxCommandEvent&) {
        if (m_canvas) m_canvas->SetBuildSelection(TowerChoice::Cannon);
    }

    void OnLongRangeSelected(wxCommandEvent&) {
        if (m_canvas) m_canvas->SetBuildSelection(TowerChoice::LongRange);
    }

    void OnTackSelected(wxCommandEvent&) {
        if (m_canvas) m_canvas->SetBuildSelection(TowerChoice::Tack);
    }

    void OnSellTower(wxCommandEvent&) {
        if (m_canvas) m_canvas->SellSelectedTower();
    }

    void OnStartWave(wxCommandEvent&) {
        if (m_canvas) m_canvas->StartWave();
    }

    void OnQuit(wxCommandEvent&) {
        Close(true);
    }
};

class HomePanel : public wxPanel
{
public:
    explicit HomePanel(wxWindow* parent)
        : wxPanel(parent, wxID_ANY)
    {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetBackgroundColour(COL_BG_DARK);

        LoadLogo();

        auto* root = new wxBoxSizer(wxVERTICAL);
        root->AddStretchSpacer();

        m_logoCtrl = new wxStaticBitmap(this, wxID_ANY, wxBitmap());
        root->Add(m_logoCtrl, 0, wxALIGN_CENTER | wxBOTTOM, 24);

        auto* playBtn = new wxButton(this, wxID_ANY, "PLAY", wxDefaultPosition, wxSize(220, 46));
        playBtn->SetBackgroundColour(wxColour("#2E5A1C"));
        playBtn->SetForegroundColour(COL_TEXT_HI);
        playBtn->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        root->Add(playBtn, 0, wxALIGN_CENTER | wxBOTTOM, 14);

        auto* quitBtn = new wxButton(this, wxID_EXIT, "QUIT", wxDefaultPosition, wxSize(220, 46));
        quitBtn->SetBackgroundColour(wxColour("#5C1A1A"));
        quitBtn->SetForegroundColour(COL_TEXT_HI);
        quitBtn->SetFont(wxFont(12, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        root->Add(quitBtn, 0, wxALIGN_CENTER);

        root->AddStretchSpacer();

        SetSizer(root);

        Bind(wxEVT_PAINT, &HomePanel::OnPaint, this);
        playBtn->Bind(wxEVT_BUTTON, &HomePanel::OnPlay, this);
        Bind(wxEVT_BUTTON, &HomePanel::OnQuit, this, wxID_EXIT);

        UpdateLogoForCurrentSize();
    }

private:
    wxStaticBitmap* m_logoCtrl {nullptr};
    wxImage m_logoImage;

    void LoadLogo()
    {
        m_logoImage.LoadFile("assets/Le_front_occidental_logo_militaire.png", wxBITMAP_TYPE_PNG);
    }

    void UpdateLogoForCurrentSize()
    {
        if (!m_logoCtrl || !m_logoImage.IsOk()) {
            return;
        }

        int panelW = GetClientSize().GetWidth();
        if (panelW <= 0) {
            return;
        }

        int targetW = std::min(900, static_cast<int>(panelW * 0.72));
        int targetH = std::max(120, static_cast<int>(targetW * m_logoImage.GetHeight() / std::max(1, m_logoImage.GetWidth())));

        wxImage scaled = m_logoImage.Copy();
        scaled.Rescale(targetW, targetH, wxIMAGE_QUALITY_HIGH);
        m_logoCtrl->SetBitmap(wxBitmap(scaled));
        Layout();
    }

    void OnPaint(wxPaintEvent&)
    {
        wxAutoBufferedPaintDC dc(this);
        dc.SetBackground(wxBrush(COL_BG_DARK));
        dc.Clear();

        wxRect r = GetClientRect();

        dc.SetPen(*wxTRANSPARENT_PEN);

        dc.SetBrush(wxBrush(wxColour(35, 43, 28, 120)));
        dc.DrawRoundedRectangle(40, 40, r.width - 80, r.height - 80, 14);

        dc.SetBrush(wxBrush(wxColour(126, 179, 57, 25)));
        dc.DrawRoundedRectangle(70, 70, r.width - 140, r.height - 140, 14);

        UpdateLogoForCurrentSize();
    }

    void OnPlay(wxCommandEvent&)
    {
        auto* game = new GameFrame();
        game->Show(true);

        wxFrame* frame = wxDynamicCast(GetParent(), wxFrame);
        if (frame) {
            frame->Destroy();
        }
    }

    void OnQuit(wxCommandEvent&)
    {
        wxFrame* frame = wxDynamicCast(GetParent(), wxFrame);
        if (frame) {
            frame->Close(true);
        }
    }
};

class HomeFrame : public wxFrame
{
public:
    HomeFrame()
        : wxFrame(nullptr,
                  wxID_ANY,
                  "Western Front",
                  wxDefaultPosition,
                  wxSize(1200, 820),
                  wxDEFAULT_FRAME_STYLE)
    {
        SetBackgroundColour(COL_BG_DARK);
        SetMinSize(wxSize(1000, 700));
        new HomePanel(this);
        Centre();
    }
};

class TowerDefenceApp : public wxApp
{
public:
    bool OnInit() override
    {
        wxInitAllImageHandlers();

        auto* frame = new HomeFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(TowerDefenceApp);