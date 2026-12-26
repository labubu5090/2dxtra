// bm2dx.dll 2026122200, build 2026-12-17 (PE timestamp 6b234e8e).
//
// This is the 012 DLL converted to 010 (Lightning). The conversion only appends
// sections, so its variants share every address and differ in SizeOfImage alone.
//
// Every address was derived from the IIDX 33 set (2026081900-010, iidx33 branch)
// and checked against the disassembly; see docs/2026122200-010.md.
for (auto const image_size: {
    0x0c671000, // Lightning + recording (17,967,256 bytes)
    0x0c9f0000, // same, before it was made smaller (22,500,864 bytes)
    0x0c4b4000, // Lightning only, no recording (17,052,824 bytes)
})
versions.push_back({
    .GAME_VERSION             = "2026122200-010",

    .DLL_CODE_SIZE            = 0x00b85c00,
    .DLL_ENTRYPOINT           = 0x00a2b8dc,
    .DLL_IMAGE_SIZE           = static_cast<std::uintptr_t>(image_size),

    // offsets: code
    .SOFT_REV_PATCH           = base + 0x00868a79, // call replaced by `mov byte ptr [rdi+5], rev`
    .INPUT_POLL_FN            = base + 0x0098d830, // IO::InputManagerIIDX vftable slot 3 (vftable @ 0xcc42b0)
    .ARENA_PHASE_PATCH        = nullptr, // left out on purpose, as in 2026102700 / 2026112400: forcing local arena would break online arena
    .MUSIC_SELECT_CTOR        = base + 0x0051ed40, // builds the mlist_sel/thumbnail textures
    .DAN_SELECT_CTOR          = base + 0x007e57b0, // CDanSelectScene vftable slot 13 (scene enter)
    .SCENE_DTOR               = base + 0x00885940, // scene teardown
    .STAGE_RESULT_FN          = base + 0x008478c0, // CStageResultScene vftable slot 16 (scene enter); sole caller of REG_DISPATCH_FN
    .RESET_STATE_FN           = base + 0x004c5af0, // memset(PLAYER_BLOCK + player * 0x3e668d0, 0, 0x3e668d0)
    .MSELECT_GENRE_C          = base + 0x0051af60, // renders the hovered entry's genre and title
    .MSELECT_GENRE_B          = base + 0x0051b124, // cmp music_entry::texture_genre, 0 (7 bytes)
    .MSELECT_GENRE_A          = base + 0x0051b20d, // call to the wide genre text renderer, text at [rsp+28h]
    .MSELECT_GENRE_TEXT_FN    = base + 0x00507a80, // callee of MSELECT_GENRE_A
    .MSELECT_GENRE_ENTRY_OFFSET = 0x28,
    .INIT_TEXT_RENDER_FN      = base + 0x00506af0, // 5 argument text wrapper; draws "Initialize Game" at (60, 80)
    .BOOT_MODEL_TEXT_CALL     = base + 0x00859f4b, // call that draws the boot model string, text at [rsp+20h]
    .TITLE_MODEL_TEXT_CALL    = base + 0x0085112c, // call that draws the title-screen model string, text at [rsp+28h]
    .TEXT_INIT_FN             = base + 0x00324200, // initialises the text property block
    .TEXT_RENDER_FN           = base + 0x00506cb0, // 6 argument ASCII text wrapper
    .RESULT_ARTIST_FN         = base + 0x0083a600, // per-frame draw of the result song info; hooked at its start so songs with a pre-rendered artist are covered too
    .LOAD_CHART_FN_B          = base + 0x0073d690, // reads one .1 chart into the scratch buffer
    .LOAD_CHART_FN_A          = base + 0x0073d7b0, // outer loader (output, player, filename, chart_index)
    .REMAP_INDEX_FN           = nullptr, // unused
    .CHART_ANALYZE_FN         = base + 0x0073c520, // boot-time chart load + analyze pass (scratch, entry, records, flag)
    .CHART_ANALYZE_RESULT     = base + 0x0073c747, // instruction after the chart fread (rax = bytes read, rdi = buffer)
    .LOAD_CHART_READ_RESULT   = base + 0x0073d778, // instruction after the play loader's final fread (rax = bytes read)
    .CHART_CALC_RADAR_FN      = base + 0x0073d040, // radar values of one difficulty
    .GET_APP_CONFIG           = base + 0x008562b0, // returns CApplicationConfig (vftable @ 0xc9bc98), not the object that holds it
    .GET_MUSIC_DATA           = base + 0x0086cf00, // returns the music_data.bin blob
    .LOAD_AUDIO_FN            = base + 0x009a3f90, // (context, sound index, file data, flags)
    .GET_SOUND_ENTRY_FN       = base + 0x009a3b30, // (sound index) -> sound bank entry
    .XRPC_APPLY_FN            = nullptr, // left out on purpose: the hook blocks lobby.* requests, which online arena needs
    .REG_DISPATCH_FN          = base + 0x00834b80, // builds and fires the music.reg request
    .REG_PATCH_ADDR           = base + 0x0083591e, // call that actually queues the score save request
    .SCORE_INVALID_FN         = base + 0x00744020, // shared by the result scene and the score save request
    .DAN_SAVE_FN              = base + 0x004ce180, // queues the dan course result (10 arguments)
    .EAAPPLI_SAVE_FN          = base + 0x004d2e50, // queues the eamuse app result (player, data)
    .MDATA_LOAD_FN            = base + 0x0084e9e0, // CMonitorCheckScene vftable slot 18 (runs after the boot analyze pass)
    .IS_BTN_DOWN_FN_A         = base + 0x0073466d, // cmp autoplay flag inside the `button pressed` helper
    .IS_BTN_DOWN_FN_B         = base + 0x0073470d, // cmp autoplay flag inside the `button held` helper
    .AUTO_BEAM_PATCH          = base + 0x008242ab, // cmp autoplay flag in the lane beam renderer
    .AUTO_BEAM_FN             = base + 0x00824050, // lane beam renderer; rcx -> per-player block whose first dword is the player index
    .CARD_OUT_VFUNC           = base + 0x00c6a0c8, // CCardOutScene vftable slot 0
    .RENDERER_PATCH           = base + 0x004e15ac, // call nop'd to freeze rendering while the vtable is swapped
    .APPLY_RANDOM_FN          = base + 0x00739040, // applies the random modifier; rcx = RANDOM_DATA
    .DARK_MODE_PATCH          = nullptr, // see DARK_MODE_GATE
    .DARK_MODE_GATE           = base + 0x00820a48, // je skipping the dark play frame when debug option 0x1c is off
    .MEASURE_PATCH            = base + 0x007398a9, // ja over the measure bar draw
    .BPM_BAR_PATCH            = base + 0x0081fdba, // start of the bpm gradient draw, replaced by a jmp past it
    .BPM_BAR_PATCH_JMP        = 0xba, // relative jump to 0x81fe79
    .PLAY_FIELD_LOAD          = base + 0x00731e90, // fills the play field note table (play field, a2, a3, type)
    .RETRY_CHECK_A            = base + 0x0082e2e8, // call testing the EFFECT button (0x40000)
    .RETRY_CHECK_B            = base + 0x0082e2fa, // call testing the VEFX button (0x80000)
    .GHOST_TARGET_FN          = base + 0x00824c09, // call that renders the '+????' ghost text (r8d = value)
    .GRAPH_TARGET_FN          = base + 0x00945215, // call that renders the 'TARGET:+????' text (r8d = value)
    .GRAPH_CONDITION          = base + 0x009451cd, // cmp gating whether the TARGET text is drawn (7 bytes)
    .FAIL_ANIMATION_FN        = base + 0x0082eafb, // call that starts the stage failed animation (dl = play it)
    .FAIL_PLAY_SFX_FN         = base + 0x0082eb2a, // call that plays the stage failed sound effect (rcx = sound id)
    .FAIL_DURATION_JMP        = base + 0x0082e4a0, // `jl` deciding whether the failed animation is still running
    .WNDPROC_FN               = base + 0x008577e0, // member window procedure (this, hwnd, msg, wparam, lparam), called by the static one at 0x858ea0
    .TIMING_HOOK_FN           = base + 0x00736fe0, // jump-table dispatcher that installs the judge windows
    .ATTRACT_SELECT_FN        = base + 0x007b8490, // picks the next attract demo chart (this, out[2], index)
    .GET_PLAY_OPTIONS_FN      = base + 0x0079bd90, // returns player options
    .PACEMAKER_TARGET_FN      = base + 0x00733bb0, // final EX score of the active pacemaker
    .SPRITE_DRAW_FN           = base + 0x0032ac50, // creates a named sprite at its native position and layer
    .JUDGE_APPLY_FN           = base + 0x00736960, // applies a note judgment; used to obtain ms timing info
    .JUDGE_DISPLAY_FN         = base + 0x00828320, // updates judge, combo, fast/slow to be drawn
    .JUDGE_DRAW_FS_KEYS_FN    = base + 0x00827af0, // draws FAST/SLOW indicator for keys (or both if combined)
    .JUDGE_DRAW_FS_SC_FN      = base + 0x00827de0, // draws the separate scratch FAST/SLOW indicator
    .JUDGE_DISPLAY_INIT_FN    = base + 0x008280b0, // initialises one player's judgment display state
    .JUDGE_PRESS_RETURN       = base + 0x00737591, // return address of general timing calculation
    .JUDGE_RELEASE_RETURN     = base + 0x0073653a, // return address of CN release timing calculation

    // offsets: data
    .GAME_MODEL               = base + 0x00f37220, // the mutable copy of the ea3 model string
    .GAME_STATE               = base + 0x0b4d6430, // bm2dx::state_t, checked field by field through its getters
    .INPUT_MANAGER            = base + 0x0bb98550, // the InputManagerIIDX singleton
    .PLAYER_BLOCK             = base + 0x0315a248, // player 0's game data block, stride 0x3e668d0
    .SCORES_P1                = base + 0x03188acc, // PLAYER_BLOCK + 0x2e884 (score updater @ 0x4c95d0)
    .SCORES_P2                = base + 0x06fef39c,
    .RIVAL_SCORES_P1          = base + 0x03b25a70, // PLAYER_BLOCK + 0x9cb828 (rival lookup @ 0x4dfc10)
    .RIVAL_SCORES_P2          = base + 0x0798c340,
    .MAX_ENTRIES              = 0x88b8, // music entries per play style in the score tables (35000 since IIDX 34)
    .D3D9_DEVICE              = base + 0x0b4d7070, // graphics manager 0xb4d6f90 + 0xe0, stored right after CreateDeviceEx
    .AUTO_PLAY                = base + 0x0b296a8c, // autoplay flag inside the play data block
    .RANDOM_DATA              = base + 0x0aff1860, // object holding the post-random lane order
    .PLAY_STATE               = base + 0x0afef780, // score/note counters, see the layout below
    .PLAY_SESSION             = base + 0x0b3a9030, // gameplay session block
    .DEAD_STATE               = base + 0x0b3a8be0, // per-player alive flags

    // layout
    .PLAY_STATE_STRIDE        = 0x370,
    .PLAY_STATE_NOTE_CURRENT  = 0x20,
    .PLAY_STATE_NOTE_TOTAL    = 0x24,
    .PLAY_SESSION_IN_GAMEPLAY = 0xc8,
    .PLAY_OPTIONS_STRIDE      = 0xbc
});
