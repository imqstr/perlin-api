# Perlin client API coverage, revision 21

Perlin exposes **392 client-callable operations** and **58 client events**, including shared and internal entries. The [revision 21 guide](REVISION21.md) describes 12 new calls. The index scans 2164 C and C++ files under src. A reference count is a navigation aid. Many callers use adapters in features/mods and systems/mods.

## Remaining gaps

| Area | Implemented | Remaining limits |
| --- | --- | --- |
| Inventory and interaction | Match inventory slots against specific recipe cells using native Bedrock tags or described Java alternatives. Read actual transaction replies. | No invented acknowledgements for protocols without replies. Java recipe discovery depends on the 1.20.1 data. Native Bedrock tag matching is limited to the client's known tags. |
| Screens and text | Style emitted widgets by theme and ID. Read form options, read and focus form fields, replace plain book drafts and queue signing. | Arbitrary native controls, general typed input, credentials and private text buffers are outside the interface. |
| Resource packs and animation | Read, patch and remove individual plugin assets. Export the plugin overlay as ZIP and watch numeric actor variables. Temporarily override numeric actor variables in the pose evaluator and stop named server animation clips locally. | No in-place rewriting of installed archives, general editing of native animation controllers or unrestricted access to the live evaluator. |
| Input and settings | Bind multiple actions atomically to a key, mouse button or controller button. List native matches. See shared bindings in settings. | Each action also accepts eight alternate inputs. Context, server restrictions and menu behavior still apply. No OS-wide input injection or bypass of consent. |
| World and session | Read cached map regions and query world serial, time, weather targets, transition and pause state, and submit ordinary local commands. | Server-authoritative writes and edition-specific map requests require support from the connected server. |
| Renderer, assets and audio | Inspect listener and owned voice state and recent mixed stereo output, manage plugin layers and GPU resources, sample renderer timing. | No direct native handles, arbitrary driver calls, global render graph replacement or microphone access. |
| Replay and diagnostics | Per-plugin event metadata history, replay jobs, benchmarks and rolling CPU and GPU measurements with common frame sequence numbers. | No native debugger, exhaustive event capture or per-command GPU trace. |
| Lifecycle and services | Inspect updater state and release choices alongside existing session and storage calls. | Installation and rollback stay with the user. Server console authority, account secrets, raw process memory and unrestricted filesystem access remain outside the plugin host. |

## Verification

The SDK tests exercise the wire contract. Focused tests exercised shared input, widget styles, actor override cleanup, book validation, runtime asset transactions and frame timing in isolation. See the [revision guide](REVISION21.md) for scope. Neither counts nor isolated tests establish full client parity.

## Client operation index

### Action (17)

`AttackEntity`, `BreakBlock`, `ClientLeaveVehicle`, `ClientOpenHeldBook`, `ClientPickBlock`, `ClientPickEntity`, `ClientReleaseItem`, `ClientSignWrite`, `ClientStopSleeping`, `Disconnect`, `InteractEntity`, `Jump`, `Look`, `Respawn`, `SwingArm`, `UseItem`, `UseOnBlock`

### Actors (16)

`ActorClipPlay`, `ActorClipStop`, `ActorClips`, `ActorVariablesGet`, `ActorVariablesSet`, `ActorWatchGet`, `ActorWatchSet`, `LocalActorGet`, `LocalActorList`, `LocalActorMove`, `LocalActorRemove`, `LocalActorSpawn`, `LocalActorUpdate`, `LocalActorVariableRemove`, `LocalActorVariableSet`, `MolangEvaluate`

### Audio (25)

`AmbientSound`, `AudioDeviceGet`, `AudioListenerGet`, `AudioMixerGet`, `AudioMixerSet`, `AudioPlaying`, `AudioStreamClose`, `AudioStreamOpen`, `AudioStreamUpdate`, `AudioStreamWrite`, `AudioVoiceFade`, `AudioVoiceInspect`, `AudioVoiceList`, `AudioVoicePause`, `AudioVoiceSeek`, `AudioVoiceStart`, `AudioVoiceStop`, `AudioVoiceUpdate`, `MicList`, `MicStart`, `MicState`, `MicStop`, `MixerMonitorRead`, `PlaySound`, `SoundStop`

### Camera (8)

`CameraControl`, `CameraDetach`, `CameraDetachGet`, `CameraState`, `CyclePerspective`, `PerspectiveGet`, `PerspectiveSet`, `WorldToScreen`

### Chat (7)

`Chat`, `ChatHistory`, `Command`, `CommandRegister`, `CommandUnregister`, `LocalMessage`, `ServerCommands`

### Content (1)

`ContentList`

### Core (19)

`ApiInfo`, `BatchApply`, `BatchRead`, `BatchSupported`, `BenchmarkGet`, `BenchmarkPresets`, `BenchmarkStart`, `Capabilities`, `ClientEventTrace`, `ClientExit`, `ClientHeadless`, `ClientPerformanceGet`, `Clock`, `FrameTraceRead`, `GameRuntimeGet`, `Log`, `Meta`, `UpdateChoicesGet`, `UpdateStatusGet`

### Entity (3)

`Entities`, `EntityById`, `PlayerList`

### Gfx (14)

`GfxClear`, `GfxDisplay`, `GfxImageLoad`, `GfxLayerConfigure`, `GfxLayerGet`, `GfxLayerList`, `GfxLayerPatchCommands`, `GfxLayerPatchVertices`, `GfxSubmit`, `GfxTextureCreate`, `GfxTextureDestroy`, `GfxTextureUpdate`, `GfxUsageGet`, `NativeInfo`

### Gpu (23)

`GpuBufferCreate`, `GpuBufferRead`, `GpuBufferWrite`, `GpuBufferWriteBatch`, `GpuComputePipelineCreate`, `GpuDestroy`, `GpuErrors`, `GpuHiddenLayers`, `GpuInfo`, `GpuLayerClear`, `GpuLayerMove`, `GpuLayerOrder`, `GpuLayerVisibility`, `GpuLayersGet`, `GpuPackLoad`, `GpuPipelineCreate`, `GpuProfileEnable`, `GpuProfileGet`, `GpuResourcesGet`, `GpuSamplerCreate`, `GpuSubmit`, `GpuTextureCreate`, `GpuTextureWrite`

### Hud (4)

`BossbarList`, `ScoreboardGet`, `SlotOverlay`, `SlotOverlayClear`

### Input (15)

`ClientAlternatesGet`, `ClientAlternatesSet`, `ClientBind`, `ClientBindMany`, `ClientBindings`, `ClientBoundActions`, `InputActions`, `InputDown`, `InputGrab`, `InputOverride`, `KeyRegister`, `KeyRegisterEx`, `MousePosition`, `TouchLayoutGet`, `TouchLayoutSet`

### Inventory (24)

`ClientContainerGet`, `ClientCreativeClone`, `ClientCreativeList`, `ClientCreativeTake`, `ClientDropCursor`, `ClientDropSlot`, `ClientFillRecipe`, `ClientHotbarKey`, `ClientOpenMount`, `ClientRecipes`, `ClientSpread`, `ClientSwapOffhand`, `Inventory`, `InventoryClick`, `InventoryClose`, `InventoryDrop`, `InventoryOpen`, `InventoryReceipts`, `InventorySelect`, `InventorySwap`, `ItemInfo`, `ItemNames`, `RecipeInspect`, `RecipeInventoryMatch`

### Mods (24)

`AsyncFramesSet`, `AsyncTaskCancel`, `AsyncTaskSubmit`, `DataJobCancel`, `DataJobGet`, `DataJobList`, `DataJobRelease`, `DataJobSubmit`, `IconSet`, `ModChannelSend`, `ModList`, `ModSend`, `PluginProfileEnable`, `PluginProfileGet`, `PluginProfileReset`, `PluginReloadSelf`, `RemoteApiGet`, `ServiceList`, `ServicePublish`, `ServiceRemove`, `TimerAcknowledge`, `TimerCancel`, `TimerList`, `TimerSet`

### Network (15)

`ConnectionStats`, `HttpRequest`, `PacketCapture`, `PacketCounters`, `PacketDrop`, `PacketInject`, `PacketName`, `PacketPeek`, `PacketResolve`, `PacketSend`, `ServerConnect`, `ServerPing`, `SocketClose`, `SocketOpen`, `SocketSend`

### Options (7)

`ClientPackFieldSet`, `ClientPackOptionsGet`, `ClientPackReset`, `ClientSubpackSet`, `OptionGet`, `OptionSet`, `Options`

### Player (12)

`ClientEmoteAssign`, `ClientEmotePlay`, `ClientEmotes`, `ClientHeldState`, `ClientMovementTune`, `PlayerEffects`, `PlayerLook`, `PlayerModelPose`, `PlayerMotion`, `PlayerSetLook`, `PlayerState`, `PlayerTeleport`

### Render (38)

`AnimationStyleSet`, `BlockOutline`, `BlockRemapClear`, `BlockRemapSet`, `BlockRemapState`, `ClientAnimationGet`, `ClientBlockLightingReplace`, `ClientFullbrightSet`, `ClientLightingGet`, `ClientPointLightsGet`, `ClientPointLightsReplace`, `ClientTime`, `ClientWeather`, `EntityBonePose`, `EntityBonePoseClear`, `EntityMesh`, `EntityMeshClear`, `EntityRenderOverride`, `FogSet`, `FrameLimit`, `FramePolicyGet`, `GpuFrameTrace`, `HandState`, `HotbarSelectionOverride`, `HurtColorOverride`, `ItemPhysicsOverride`, `ParticleSpawn`, `PostEffect`, `PostEffectAvailable`, `PostEffectGet`, `ScreenTint`, `SkinOverride`, `TerrainMaterialsSet`, `ViewModel`, `WorldBoxes`, `WorldLines`, `WorldMesh`, `WorldMeshClear`

### Replay (8)

`MomentsSave`, `MomentsStatus`, `ReplayJobCancel`, `ReplayJobsGet`, `ReplayResult`, `ReplayStatus`, `ReplaySubmit`, `ReplayTimelineGet`

### Resources (15)

`ClientPackExport`, `InstalledPacks`, `PackRegister`, `PackStackGet`, `PackStackSet`, `ReloadResources`, `ResourceLayerFiles`, `ResourceLayerList`, `ResourceLayerRead`, `ResourcePacks`, `RuntimeAssetRead`, `RuntimeAssetsList`, `RuntimeAssetsPatch`, `RuntimeAssetsReplace`, `ShaderPackSet`

### Settings (3)

`SettingGet`, `SettingList`, `SettingSet`

### Storage (9)

`CopyFile`, `DownloadFile`, `MoveFile`, `StorageExists`, `StorageList`, `StorageMakeDir`, `StorageRead`, `StorageRemove`, `StorageWrite`

### Ui (53)

`BookDraftRead`, `BookDraftReplace`, `BookEditState`, `BookPageSet`, `BookSave`, `BookSign`, `BookStep`, `ClientBookGet`, `ClientFormChoose`, `ClientFormGet`, `ClipboardRead`, `CopyToClipboard`, `CustomScreenButtonsReplace`, `CustomScreenGet`, `DebugLines`, `DiscordPresenceSet`, `FormEditField`, `FormFieldOptions`, `FormFieldText`, `FormFocus`, `FormPress`, `FormSubmit`, `FormValues`, `HudElementSet`, `HudElementTransform`, `HudLayoutGet`, `LoadingOverlay`, `OpenModSettings`, `OpenScreen`, `OpenUrl`, `Screen`, `ScreenButtonAdd`, `ScreenButtonRemove`, `ScreenCloseCustom`, `ScreenOpenCustom`, `ScreenReplace`, `ScreenReplaceList`, `TakeScreenshot`, `Title`, `TitleState`, `Toast`, `ToggleHud`, `TooltipAppend`, `Translate`, `UiClear`, `UiMeasure`, `UiSubmit`, `WidgetPatchesSet`, `WidgetStylesSet`, `WidgetThemeGet`, `WidgetTreeGet`, `WindowControl`, `WindowState`

### World (32)

`Aim`, `Block`, `BlockEntityData`, `BlockNames`, `BlockProps`, `BreakProgress`, `ChunkLoaded`, `ClientBlockGet`, `ClientBlockSet`, `ClientChunkStatus`, `ClientCommandResult`, `ClientLightSampleAt`, `ClientMapList`, `ClientMapRead`, `ClientMapRegion`, `ClientMapRequest`, `ClientRegionSnapshot`, `ClientSessionGet`, `ClientWaypoints`, `DisplayName`, `FindBlocks`, `LocalWorldCommand`, `LocalWorldPause`, `LocalWorldStatus`, `MapChunk`, `Raycast`, `Region`, `SceneStateGet`, `VirtualChunkRemove`, `VirtualSectionSet`, `WorldClockGet`, `WorldState`

## Client event index

`AfterHandTick`, `AsyncTask`, `BeforeHandTick`, `BlockChanged`, `ChatReceived`, `ChatSending`, `ChunkLoaded`, `ChunkUnloaded`, `ClientStopping`, `Command`, `Connected`, `ContentAnnounced`, `Damage`, `Death`, `DimensionChanged`, `Disconnected`, `EntityAdded`, `EntityRemoved`, `Frame`, `GpuReadback`, `GpuReset`, `HttpResponse`, `Interact`, `Key`, `KeyRaw`, `LevelLoaded`, `LevelUnloaded`, `Load`, `Look`, `MicData`, `ModChannel`, `ModMessage`, `ModsLoaded`, `MouseButton`, `MouseMove`, `MouseWheel`, `Packet`, `ResourcesReloaded`, `Respawned`, `ScreenButton`, `ScreenChanged`, `ScreenRender`, `ScreenReplaceFrame`, `ServerPing`, `SettingChanged`, `SlotChanged`, `SlotClick`, `SocketClose`, `SocketData`, `SocketOpen`, `Sound`, `TextInput`, `Tick`, `Title`, `Toast`, `Tooltip`, `Unload`, `WindowFocus`

## Source inventory

| Area | Files | Distinct client operation references |
| --- | ---: | ---: |
| client/application | 42 | 30 |
| client/features/audio | 2 | 0 |
| client/features/debug | 2 | 0 |
| client/features/interaction | 16 | 0 |
| client/features/mods | 21 | 342 |
| client/features/packs | 2 | 0 |
| client/features/replay | 11 | 0 |
| client/features/servers | 3 | 0 |
| client/features/singleplayer | 2 | 0 |
| client/features/worldview | 23 | 0 |
| client/platform | 42 | 0 |
| client/screen | 138 | 0 |
| client/services/account | 7 | 0 |
| client/services/control | 2 | 0 |
| client/services/discord | 5 | 0 |
| client/services/reports | 2 | 0 |
| client/services/update | 4 | 0 |
| client/systems/actor | 124 | 0 |
| client/systems/attachable | 15 | 0 |
| client/systems/audio | 15 | 0 |
| client/systems/bindings | 6 | 0 |
| client/systems/blocks | 29 | 0 |
| client/systems/camera | 4 | 0 |
| client/systems/config | 8 | 0 |
| client/systems/diagnostics | 28 | 0 |
| client/systems/entity | 54 | 0 |
| client/systems/gfx | 22 | 0 |
| client/systems/hand | 18 | 0 |
| client/systems/hud | 9 | 0 |
| client/systems/i18n | 2 | 0 |
| client/systems/input | 12 | 0 |
| client/systems/javashaders | 52 | 1 |
| client/systems/mods | 19 | 151 |
| client/systems/multiplayer | 176 | 0 |
| client/systems/particle | 8 | 0 |
| client/systems/player | 485 | 0 |
| client/systems/preview | 2 | 0 |
| client/systems/renderer | 199 | 0 |
| client/systems/replay | 36 | 0 |
| client/systems/resources | 58 | 0 |
| client/systems/sprites | 15 | 0 |
| client/systems/storage | 7 | 0 |
| client/systems/text | 16 | 0 |
| client/ui | 102 | 0 |
| main.cpp | 1 | 0 |
| network | 132 | 0 |
| render | 8 | 0 |
| util | 77 | 0 |
| world | 101 | 0 |
