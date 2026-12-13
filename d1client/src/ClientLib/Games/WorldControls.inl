namespace {
struct WorldControls {
    bool looking=false, dragged=false, release=false, cast=false;
    DWORD castTime=0;
    bool basic=false, interact=false;
    int x=0,y=0;
    DWORD nextMove=0;
    int tapX=0,tapZ=0;
    DWORD tapTime=0;
    bool available() const {
        return World3D::Enabled() && !ClientPlatform::DisplayPanelOpen() && !gC_vs_ui.IsRunningArrowTile() && !gC_vs_ui.IsRunningCrazyMine() &&
            !gC_vs_ui.IsInputMode() && !g_pUIDialog->IsLockInput() &&
            !g_pUIDialog->IsRunningPCTalkDlg() && !gC_vs_ui.IsRunningInputNameWindow() &&
            !g_pInput->KeyDown(DIK_LCONTROL) && !g_pInput->KeyDown(DIK_RCONTROL) &&
            !g_pInput->KeyDown(DIK_LMENU) && !g_pInput->KeyDown(DIK_RMENU);
    }
    // A keyboard attack has no matching mouse release. Cancel its repeat
    // before ProcessInput's repeat gate when the player issues a new order.
    void interrupt() {
        World3D::Current().autoRun=false;
        basic=cast=interact=false;
        if (g_pPlayer && !g_pPlayer->IsDead() && g_pPlayer->IsRepeatAction()) {
            g_pPlayer->UnSetRepeatAction();
            g_pPlayer->TraceNULL();
            g_pPlayer->UnSetLockMode();
        }
    }
    bool key(CWindowInput::E_KEYBOARD_EVENT event, DWORD code) {
        bool down=event==CWindowInput::KEYDOWN;
        if (code==DIK_F11 && g_pInput->KeyDown(DIK_LCONTROL)) {
            if (down) {
                interrupt();
                World3D::Toggle();
                *this=WorldControls{};
                g_pTopView->SetFirstDraw();
            }
            return true;
        }
        if (!available()) return false;
        if(code==DIK_W && down && (g_pInput->KeyDown(DIK_LSHIFT) || g_pInput->KeyDown(DIK_RSHIFT))) {
            bool previous=World3D::Current().autoRun;
            interrupt();
            World3D::Current().autoRun=!previous;
            return true;
        }
        if(down && (code==DIK_R || code==DIK_SPACE)) World3D::Current().autoRun=false;
        if (code==DIK_TAB) {
            if (down) { interrupt(); World3D::CycleTarget(g_pInput->KeyDown(DIK_LSHIFT) || g_pInput->KeyDown(DIK_RSHIFT)); }
            return true;
        }
        if (code==DIK_Q || code==DIK_E) {
            if (down) World3D::Orbit(code==DIK_Q?32.f:-32.f,0);
            return true;
        }
        if (code==DIK_F) {
            if (down) { interrupt(); interact=true; castTime=g_CurrentTime; }
            return true;
        }
        if (code==DIK_R) {
            if (down) { basic=true; castTime=g_CurrentTime; }
            return true;
        }
        if (code==DIK_SPACE) {
            if (down) { interrupt(); cast=true; castTime=g_CurrentTime; }
            return true;
        }
        if (code==DIK_ESCAPE && (World3D::Current().autoRun || World3D::LockedTarget() || g_pPlayer->IsRepeatAction())) {
            if (down) { interrupt(); World3D::SetTarget(0); }
            return true;
        }
        if (code!=DIK_W && code!=DIK_A && code!=DIK_S && code!=DIK_D) return false;
        if (down) {
            interrupt();
            tapX=(code==DIK_D)-(code==DIK_A);
            tapZ=(code==DIK_W)-(code==DIK_S);
            tapTime=g_CurrentTime;
        }
        return true;
    }
    bool mouse(CWindowInput::E_MOUSE_EVENT event,int px,int py) {
        if (!World3D::Enabled() || gC_vs_ui.IsRunningArrowTile() || gC_vs_ui.IsRunningCrazyMine()) return false;
        if (event==CWindowInput::LEFTDOWN && !g_bUIInput && available()) interrupt();
        if (event==CWindowInput::RIGHTDOWN && !g_bUIInput && !g_pUIDialog->IsLockInput()) {
            x=px; y=py; looking=true; dragged=false;
            g_pInput->m_rb_down=FALSE;
            return true;
        }
        if (looking && (event==CWindowInput::MOVE || event==CWindowInput::RIGHTUP)) {
            if (dragged || abs(px-x)+abs(py-y)>4) {
                dragged=true;
                World3D::Orbit(float(px-x),float(py-y));
                x=px; y=py;
            }
            if (event==CWindowInput::RIGHTUP) {
                looking=false;
                g_pInput->m_rb_up=FALSE;
                // Dispatch a short right click through the original skill path.
                if (!dragged) { interrupt(); g_pInput->m_rb_down=TRUE; release=true; }
            }
            return true;
        }
        if (event==CWindowInput::WHEELUP || event==CWindowInput::WHEELDOWN) {
            // Wheel input can arrive before this frame's hover update.
            // Some wheel sources supply no coordinates. Use the same
            // sampled cursor as the HUD, then dispatch to one owner.
            const bool up=event==CWindowInput::WHEELUP;
            if (gC_vs_ui.MouseControl(M_MOVING,g_x,g_y))
                gC_vs_ui.MouseControl(up?M_WHEEL_UP:M_WHEEL_DOWN,g_x,g_y);
            else if (!g_pUIDialog->IsLockInput())
                World3D::Zoom(up?1:-1);
            return true;
        }
        return false;
    }
    void walk() {
        if (!available() || g_pPlayer->IsDead() || g_pPlayer->IsRepeatAction() || !g_pPlayer->IsNotDelay() ||
            g_pPlayer->HasEffectStatus(EFFECTSTATUS_INSTALL_TURRET) || g_pPlayer->HasEffectStatus(EFFECTSTATUS_ETERNITY_PAUSE) ||
            g_pEventManager->GetEventByFlag(EVENTFLAG_DENY_INPUT_KEYBOARD) || (nextMove && (int)(g_CurrentTime-nextMove)<0)) return;
        int turn=!!g_pInput->KeyDown(DIK_Q)-!!g_pInput->KeyDown(DIK_E);
        if (turn) World3D::Orbit(turn*g_UpdateDelay*.21f,0);
        int dx,dz;
        int right=!!g_pInput->KeyDown(DIK_D)-!!g_pInput->KeyDown(DIK_A);
        bool& automatic=World3D::Current().autoRun;
        int forward=(automatic || g_pInput->KeyDown(DIK_W))-!!g_pInput->KeyDown(DIK_S);
        if (!right && !forward && g_CurrentTime-tapTime<160) { right=tapX; forward=tapZ; }
        tapX=tapZ=0;
        World3D::Direction(right,forward,dx,dz);
        if (!dx && !dz) return;
        int x=g_pPlayer->GetX()+dx,y=g_pPlayer->GetY()+dz;
        if (x<0 || y<0 || x>=g_pZone->GetWidth() || y>=g_pZone->GetHeight()) { automatic=false;return; }
        const auto& tile=g_pZone->GetSector(x,y);
        if (!tile.IsPortal() && (g_pPlayer->IsFlyingCreature()?tile.IsBlockFlying():tile.IsBlockGround())) { automatic=false;return; }
        if(automatic && tile.IsPortal()) { automatic=false;return; }
        if (g_pPlayer->SetMovePosition(x,y)) {
            g_pPlayer->TraceNULL();
            g_pPlayer->SetNextActionToMove();
            nextMove=g_CurrentTime+85;
        } else automatic=false;
    }
} worldControls;
}
