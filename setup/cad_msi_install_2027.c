// CAD install helper for 2027 SP0 (docs/R2027X.md; INSTALL step 8 commands with this file). Run setup/prepare_design_install.py first: it
// extracts and CRC-checks spatialiop.zip into INSTALLDIR/spiop/files.
// 2027 SP0: the custom action set_InstallDesktopExtra turns ADDLOCAL=ALL into "ALL,i386_Treehouse", which Wine's msi does not treat
// as ALL: it installs nothing and still returns success. So ADDLOCAL lists every feature of this MSI explicitly (all of the
// Feature table except InstallFiles).
// ponytail: pinned local 2027 SP0/default Steam profile; generalize only after CAD startup works.
typedef unsigned short WCHAR;
typedef unsigned HANDLE;
__declspec(dllimport) unsigned MsiSetInternalUI(unsigned,void *);
__declspec(dllimport) unsigned MsiEnableLogW(unsigned,const WCHAR *,unsigned);
__declspec(dllimport) unsigned MsiInstallProductW(const WCHAR *,const WCHAR *);
__declspec(dllimport) unsigned MsiOpenDatabaseW(const WCHAR *,const WCHAR *,HANDLE *);
__declspec(dllimport) unsigned MsiDatabaseOpenViewW(HANDLE,const WCHAR *,HANDLE *);
__declspec(dllimport) unsigned MsiViewExecute(HANDLE,HANDLE);
__declspec(dllimport) unsigned MsiViewFetch(HANDLE,HANDLE *);
__declspec(dllimport) unsigned MsiRecordGetStringW(HANDLE,unsigned,WCHAR *,unsigned *);
__declspec(dllimport) unsigned MsiDatabaseCommit(HANDLE);
__declspec(dllimport) unsigned MsiCloseHandle(HANDLE);
__declspec(dllimport) void ExitProcess(unsigned);
#define PACKAGE L"C:\\users\\steamuser\\Downloads\\3DEXPERIENCE SOLIDWORKS Downloads\\2027 SP0\\swwi\\data\\solidworks-proton-preextracted.msi"
static void check(unsigned r) { if(r) ExitProcess(r); }
void entry(void) {
 HANDLE db=0,view=0,record=0; WCHAR target[128]; unsigned n=128;
 check(MsiOpenDatabaseW(PACKAGE,(const WCHAR *)1,&db));
 check(MsiDatabaseOpenViewW(db,L"SELECT `Target` FROM `CustomAction` WHERE `Action` = 'InstallSpatialIOP'",&view));
 check(MsiViewExecute(view,0)); check(MsiViewFetch(view,&record));
 check(MsiRecordGetStringW(record,1,target,&n));
 const WCHAR *expected=L"WIDll_InstallSpatialIOP";
 for(unsigned i=0;;i++){if(target[i]!=expected[i])ExitProcess(87);if(!expected[i])break;}
 MsiCloseHandle(record);MsiCloseHandle(view);
 check(MsiDatabaseOpenViewW(db,L"UPDATE `InstallExecuteSequence` SET `Condition` = '0' WHERE `Action` = 'InstallSpatialIOP'",&view));
 check(MsiViewExecute(view,0)); MsiCloseHandle(view);
 check(MsiDatabaseCommit(db));MsiCloseHandle(db);
 MsiSetInternalUI(2,0);
 check(MsiEnableLogW(0x3fff,L"C:\\sw-design-preextracted.log",0));
 check(MsiInstallProductW(PACKAGE,L"SWXIM=1 SLDIM=1 ARPSYSTEMCOMPONENT=1 REBOOT=ReallySuppress INSTALLDIR=\"C:\\Program Files\\Dassault Systemes\\SOLIDWORKS Apps 2027\\SOLIDWORKS\" ADDLOCAL=CEF,dspbr,English,Manuals,Motion,PCB,ScanTo3D,SolidWorks,AddIns,BOData,CoreSolidWorksTaskScheduler,BOEnglish,BOHelpFiles_English,BOProgramFiles,ProgramFiles,CFEnglish,CFSupportedLanguages,CFHelpFiles,COSMOSFloXpress,CFHelpFiles_English,CFProgramFiles,SolidWorksCosting,CTSData,CTSSupportedLanguages,CTSEnglish,CTSProgramFiles,CWData,CircuitWorks,CWExamples,CWHelpFiles,CWHelpFiles_English,CWProgramFiles,Chm_English,HelpFiles_English,i386_ProgramFiles,i386_CosmosXpressFiles,CosmosXpressCVM,DCData,SolidWorksDesignChecker,DCDataFiles,DCSupportedLanguages,DCEnglish,DCProgramFiles,DFData,DFMXpress,DFEnglish,DFSupportedLanguages,DFHelpFiles,DFHelpFiles_English,DFProgramFiles,DistributiveTaskScheduler,DTSData,DTSSupportedLanguages,DTSEnglish,DTSInterops,DTSProgramFiles,DriveWorksXpress,DWData,DWEnglish,DWSupportedLanguages,DWHelpFiles,DWHelpFiles_English,DWProgramFiles,SupportedLanguages,ExampleFiles,FWSupportedLanguages,FWEnglish,FeatureWorks,FWHelpFiles,FWHelpFiles_English,FWProgramFiles,FlexLmFiles,HelpFiles,HelpFiles_API,i386_TBEnglish,TBEnglish,TBProgramFiles,i386_TBProgramFiles,i386_ThemeEditor,i386_ThirdPtyFiles,i386_ThirdPtyLeadToolsFiles,i386_Interops,i386_ThirdPty_Interops,i386_Treehouse,i386_UTEnglish,UTEnglish,i386_UTProgramFiles,UTProgramFiles,i386_VistaFiles,i386_XPSFiles,i386_print3d,i386_sldPartReviewer,i386_sldSound,sldcatiax,swVBAServer,Intel_Modules,Intel_Modules_Ageia,Intel_ProgramFiles,Learn,Manuals_English,MotionSupportedLanguages,MotionEnglish,MotionProgramFiles,SolidWorksRoutedsystems,PNData,PNSupportedLanguages,PNEnglish,PNHelpFiles,PNHelpFiles_English,PNProgramFiles,ProgramData,RLMSupportedLanguages,RLMEnglish,RtLibraryManager,RLMProgramFiles,SolidWorksDoctor,RXData,RXEnglish,RXSupportedLanguages,RXProgramFiles,RealViewGraphicsdisplay,SCProgramFiles,SldGreen,SGData,SGSupportedLanguages,SGEnglish,SGGraphics,SGIcons,SGMap,SGProgramFiles,SGThirdPtyFiles,STData,STEnglish,STSupportedLanguages,STProgramFiles,SampleFiles,Shaders,ShadersData,ShadersSoft,Simulation,SimulationData,SimulationSupportedLanguages,SimulationEnglish,SimulationExampleFiles,SimulationLicense,SimulationProgramFiles,SimulationSolvers,SimulationTopology,SimulationTopologyCode,SimulationTopologyReffiles,SimulationTopologySmatsoresources,SimulationTopologyTools,SimulationUtilities,SolidWorksToolbox,SolidWorksUtilities,SupportFiles_English,SwTeamHub,TAHelpFiles,TolAnalyst,TAHelpFiles_English,TAProgramFiles,TBData,TBSupportedLanguages,TBHelpFiles,TBHelpFiles_English,TBSampleFiles,ToolsFiles,UTSupportedLanguages,UTHelpFiles,UTHelpFiles_English,VBSupportedLanguages,VBEnglish,VBProgramFiles,Vsta3,i386_Api_Interops,i386_BOEnglish,i386_CFEnglish,i386_CFProgramFiles,i386_CgmiFiles,i386_CircuitWorks,i386_DCProgramFiles,i386_DCubeFiles,i386_DFEnglish,i386_DFProgramFiles,i386_DTSEnglish,i386_DWEnglish,i386_English,i386_FWEnglish,i386_FWProgramFiles,i386_HoopsExchange,i386_HoopsPublish,i386_NVidia,i386_PNProgramFiles,i386_Plugins,i386_PropertyManagerUpload,i386_PropertyPages,i386_PropertyTabBuilder,i386_RLMEnglish,i386_RXProgramFiles,i386_RhinoFiles,i386_SGEnglish,i386_STEnglish,i386_STProgramFiles,i386_SWFiles,i386_SpatialIOP,i386_SupportedLanguages,i386_SwLoginManager,i386_SwiftFiles,IF_Chinese,IF_ChineseSimplified,IF_Czech,IF_English,IF_French,IF_German,IF_Italian,IF_Japanese,IF_Korean,IF_LayoutFiles,IF_Polish,IF_PortugueseBrazilian,IF_Russian,IF_Spanish,IF_Turkish TOOLBOXFOLDER=\"C:\\users\\Public\\Documents\\SOLIDWORKS\\SOLIDWORKS Data\" OFFICEOPTION=3"));
 ExitProcess(0);
}
