#include "pch.h"
#include "CppUnitTest.h"

#include "redguard.h"
#include "3dfx.h"
#include "animate.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "collide.h"
#include "combat.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxtex.h"
#include "glide.h"
#include "ini.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mprintf.h"
#include "obj_load.h"
#include "object.h"
#include "obtask.h"
#include "parse.h"
#include "player.h"
#include "pvolist.h"
#include "rai.h"
#include "rtx.h"
#include "saveobj.h"
#include "shell.h"
#include "system.h"
#include "tables.h"
#include "vector.h"
#include "world.h"

#include "WatcomEmulation.h"
#include "SmackEmulation.h"

#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include <windows.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace RedguardNewTest
{
    static std::mutex SharedStateLock;

    class GlideHeadlessForTests
    {
    public:
        GlideHeadlessForTests()
        {
            GlideSst::SetHeadless(1);
        }
    };

    static GlideHeadlessForTests GlideHeadlessMode;

    static char *Mutable(const char *str)
    {
        return const_cast<char *>(str);
    }

    static void ReportExpectedOutput(const char *strMessage)
    {
        fprintf(stderr, "%s\n", strMessage);
        Logger::WriteMessage(strMessage);
    }

    class TempTextFile
    {
    public:
        TempTextFile(const char *strName, const char *strContents)
        {
            char strPath[MAX_PATH];

            GetTempPathA(MAX_PATH, strPath);
            strcat_s(strPath, strName);
            fullPath = strPath;

            FILE *file = nullptr;

            if (fopen_s(&file, fullPath.c_str(), "wb") == 0 && file != nullptr)
            {
                fwrite(strContents, 1, strlen(strContents), file);
                fclose(file);
            }
        }

        ~TempTextFile()
        {
            DeleteFileA(fullPath.c_str());
        }

        char *Path() const
        {
            return const_cast<char *>(fullPath.c_str());
        }

    private:
        std::string fullPath;
    };

    class TempBinaryFile
    {
    public:
        TempBinaryFile(const char *strName, const unsigned char *pvData, size_t iSize)
        {
            char strPath[MAX_PATH];

            GetTempPathA(MAX_PATH, strPath);
            strcat_s(strPath, strName);
            fullPath = strPath;

            FILE *file = nullptr;

            if (fopen_s(&file, fullPath.c_str(), "wb") == 0 && file != nullptr)
            {
                fwrite(pvData, 1, iSize, file);
                fclose(file);
            }
        }

        ~TempBinaryFile()
        {
            DeleteFileA(fullPath.c_str());
        }

        char *Path() const
        {
            return const_cast<char *>(fullPath.c_str());
        }

    private:
        std::string fullPath;
    };

    class TempSearchDirectory
    {
    public:
        TempSearchDirectory(const char *strName, const std::vector<const char *> &rgFileNames)
        {
            char strPath[MAX_PATH];

            GetTempPathA(MAX_PATH, strPath);
            strcat_s(strPath, strName);
            fullPath = strPath;
            fileNames = rgFileNames;

            CreateDirectoryA(fullPath.c_str(), nullptr);

            for (const char *strFileName : fileNames)
            {
                std::string strFilePath = fullPath + "\\" + strFileName;
                FILE *file = nullptr;

                if (fopen_s(&file, strFilePath.c_str(), "wb") == 0 && file != nullptr)
                {
                    fwrite("0123456789", 1, 10, file);
                    fclose(file);
                }
            }
        }

        ~TempSearchDirectory()
        {
            for (const char *strFileName : fileNames)
            {
                std::string strFilePath = fullPath + "\\" + strFileName;
                DeleteFileA(strFilePath.c_str());
            }

            RemoveDirectoryA(fullPath.c_str());
        }

        char *Path() const
        {
            return const_cast<char *>(fullPath.c_str());
        }

    private:
        std::string fullPath;
        std::vector<const char *> fileNames;
    };

    class RaiScriptFixture
    {
    public:
        RaiScriptFixture()
        {
            memset(&recMap, 0, sizeof(recMap));
            memset(&recScript, 0, sizeof(recScript));

            recMap.iMapRecordCount = 1;
            recMap.pvMapRecordBlock = &recScript;

            pvSavedRaiChain = pvRaiChain1A6406;
            iSavedRaiOpen = bRaiSystemOpen1A640A;
            strcpy(strSavedPathSOUP386, strPathSOUP386);

            pvRaiChain1A6406 = &recMap;
            bRaiSystemOpen1A640A = TRUE;
            strcpy(strPathSOUP386, "SOUP386\\");
        }

        ~RaiScriptFixture()
        {
            pvRaiChain1A6406 = pvSavedRaiChain;
            bRaiSystemOpen1A640A = iSavedRaiOpen;
            strcpy(strPathSOUP386, strSavedPathSOUP386);
        }

        RaiScriptRecord *Script()
        {
            return &recScript;
        }

        void SetLocalVariableBlock(intptr_t *piBlock)
        {
            recMap.piLocalVariableBlock = piBlock;
        }

    private:
        RaiMapRecord recMap;
        RaiScriptRecord recScript;
        RaiMapRecord *pvSavedRaiChain;
        int iSavedRaiOpen;
        char strSavedPathSOUP386[128];
    };

    class ShellChainFixture
    {
    public:
        ShellChainFixture()
        {
            pvSavedChain = pvShellChain1A643C;
            iSavedEnabled = bShellSystemEnabled1A6444;
            ptrSavedSoundOwner = ptrShellSoundOwner1A6440;

            pvShellChain1A643C = NULL;
            bShellSystemEnabled1A6444 = TRUE;
            ptrShellSoundOwner1A6440 = 0;
        }

        ~ShellChainFixture()
        {
            ShellRecord *pvRecord = pvShellChain1A643C;

            while (pvRecord != NULL)
            {
                ShellRecord *pvNext = pvRecord->pNext;
                FreeShellRecord(pvRecord);
                pvRecord = pvNext;
            }

            pvShellChain1A643C = pvSavedChain;
            bShellSystemEnabled1A6444 = iSavedEnabled;
            ptrShellSoundOwner1A6440 = ptrSavedSoundOwner;
        }

    private:
        ShellRecord *pvSavedChain;
        int iSavedEnabled;
        intptr_t ptrSavedSoundOwner;
    };

    class TempDirectory
    {
    public:
        TempDirectory(const char *strName)
        {
            char strPath[MAX_PATH];

            GetTempPathA(MAX_PATH, strPath);
            strcat_s(strPath, strName);
            fullPath = strPath;

            CreateDirectoryA(strPath, nullptr);
        }

        ~TempDirectory()
        {
            RemoveDirectoryA(fullPath.c_str());
        }

        const std::string &Path() const
        {
            return fullPath;
        }

    private:
        std::string fullPath;
    };

    class FxArtPathScope
    {
    public:
        FxArtPathScope(const char *strPath)
        {
            strcpy_s(strPrevious, ART_PATH_SIZE, strPathFXART);
            strcpy_s(strPathFXART, ART_PATH_SIZE, strPath);
        }

        ~FxArtPathScope()
        {
            strcpy_s(strPathFXART, ART_PATH_SIZE, strPrevious);
        }

    private:
        char strPrevious[ART_PATH_SIZE];
    };

    class ArtPathScope
    {
    public:
        ArtPathScope()
        {
            char strDirectory[MAX_PATH];

            strcpy_s(strPrevious, THREEDFX_PATH_SIZE, str3dfxArtPath1A800C);

            GetTempPathA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, strDirectory);
        }

        ~ArtPathScope()
        {
            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, strPrevious);
        }

    private:
        char strPrevious[THREEDFX_PATH_SIZE];
    };

    class SystemIniScope
    {
    public:
        SystemIniScope()
            : systemIniFile("SYSTEM.INI", "[system]\r\n")
        {
            char strDirectory[MAX_PATH];

            GetCurrentDirectoryA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            previousDirectory = strDirectory;

            GetTempPathA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            SetCurrentDirectoryA(strDirectory);

            ParseCloseFile();
        }

        ~SystemIniScope()
        {
            ParseCloseFile();
            SetCurrentDirectoryA(previousDirectory.c_str());
        }

    private:
        TempTextFile systemIniFile;
        std::string previousDirectory;
    };

    static constexpr int COL_SAMPLE_HEADER_SIZE = 8;
    static constexpr int COL_SAMPLE_TABLE_SIZE = PALETTE_COLOR_COUNT * 3;
    static constexpr int COL_SAMPLE_SIZE = COL_SAMPLE_HEADER_SIZE + 2 * COL_SAMPLE_TABLE_SIZE;

    static int FirstTableColor(int iColor)
    {
        return (iColor << 16) | ((255 - iColor) << 8) | ((7 * iColor) & 0xFF);
    }

    static int SecondTableColor(int iColor)
    {
        return ((255 - iColor) << 16) | (iColor << 8) | ((11 * iColor) & 0xFF);
    }

    static std::vector<unsigned char> MakeColorTableSample()
    {
        std::vector<unsigned char> sample((size_t)COL_SAMPLE_SIZE);

        memcpy(sample.data(), "RGFXCOL1", COL_SAMPLE_HEADER_SIZE);

        for (int iColor = 0; iColor != PALETTE_COLOR_COUNT; iColor++)
        {
            int iFirst = COL_SAMPLE_HEADER_SIZE + 3 * iColor;
            int iSecond = COL_SAMPLE_HEADER_SIZE + COL_SAMPLE_TABLE_SIZE + 3 * iColor;

            sample[static_cast<size_t>(iFirst)] = static_cast<unsigned char>(iColor);
            sample[static_cast<size_t>(iFirst) + 1] = static_cast<unsigned char>(255 - iColor);
            sample[static_cast<size_t>(iFirst) + 2] = static_cast<unsigned char>(7 * iColor);

            sample[static_cast<size_t>(iSecond)] = static_cast<unsigned char>(255 - iColor);
            sample[static_cast<size_t>(iSecond) + 1] = static_cast<unsigned char>(iColor);
            sample[static_cast<size_t>(iSecond) + 2] = static_cast<unsigned char>(11 * iColor);
        }

        return sample;
    }

    TEST_CLASS(ParseTests)
    {
    public:
        TEST_METHOD(NormalizeStringLowerCasesAndFoldsTheSeparatorAroundEquals)
        {
            Assert::AreEqual("key = 1", ParseNormalizeString(Mutable("KEY = 1")));
        }

        TEST_METHOD(NormalizeStringDropsTheSpaceBeforePunctuation)
        {
            Assert::AreEqual("a(1,2)", ParseNormalizeString(Mutable("A( 1 , 2 )")));
        }

        TEST_METHOD(OpenFileDropsCommentsAndFoldsWhitespace)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_canon.ini",
                              "[system]\r\n"
                              "; a comment\r\n"
                              "volume   =   42\r\n");

            char *pbData = ParseOpenFile(file.Path());

            Assert::IsNotNull(pbData);
            Assert::IsTrue(strstr(pbData, "volume = 42") != nullptr);
            Assert::IsTrue(strstr(pbData, "comment") == nullptr);

            ParseCloseFile();
        }

        TEST_METHOD(FindSectionReturnsTheFirstLineAfterTheHeader)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_sectn.ini",
                              "[other]\r\n"
                              "a = 1\r\n"
                              "[system]\r\n"
                              "volume = 42\r\n");

            ParseOpenFile(file.Path());

            char *pbPosition = ParseFindSection(Mutable("system"));

            Assert::IsNotNull(pbPosition);
            Assert::AreEqual("volume = 42\n", pbPosition);
            Assert::IsFalse(ParseIsSectionHeader(pbPosition) != 0);

            Assert::AreEqual("volume", ParseReadKey(pbPosition));

            Assert::IsNotNull(ParseNextLine(pbPosition));
            Assert::IsTrue(ParseIsSectionHeader(ParseNextLine(pbPosition)) != 0);

            ParseCloseFile();
        }


        TEST_METHOD(NextListItemWalksTheCommaSeparatedValues)
        {
            char *pbPosition = ParseNextListItem(Mutable("a,b,c"));
            Assert::AreEqual("b,c", pbPosition);

            pbPosition = ParseNextListItem(pbPosition);
            Assert::AreEqual("c", pbPosition);

            pbPosition = ParseNextListItem(pbPosition);
            Assert::AreEqual("", pbPosition);
        }

        TEST_METHOD(ReadKeyStopsAtThePlusPlusAndMinusMinusMarkers)
        {
            Assert::AreEqual("++", ParseReadKey(Mutable("++rest")));
            Assert::AreEqual("--", ParseReadKey(Mutable("--rest")));
        }

        TEST_METHOD(WrapTextBreaksBeforeWordsThatDoNotFit)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Assert::IsTrue(strcmp(ParseWrapText(Mutable("aaaa bbbb cccc"), 10, 2, 0), "  aaaa \n  bbbb \n  cccc") == 0);
        }

        TEST_METHOD(WrapTextKeepsTheLineBreaksOfTheSource)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Assert::IsTrue(strcmp(ParseWrapText(Mutable("ab\ncd"), 10, 0, 0), "ab\ncd") == 0);
        }

        TEST_METHOD(WrapTextLeavesTheBufferEmptyWhenTheIndentsLeaveNoRoom)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Assert::AreEqual(0, static_cast<int>(strlen(ParseWrapText(Mutable("abcd"), 10, 6, 6))));
        }

        TEST_METHOD(ReadFlagEquatesStopsAtTheHeaderOfTheFollowingSection)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);

            int iTextMode = bRtxTextMode1A5B44;
            bRtxTextMode1A5B44 = 1;

            TempTextFile file("rg_equs.def",
                              "[equates]\r\n"
                              "alpha 1\r\n"
                              "beta 2\r\n"
                              "gamma alpha\r\n"
                              "; a comment\r\n"
                              "\r\n"
                              "auto\r\n"
                              "\tdelta\r\n"
                              "\tepsilon = delta\r\n"
                              "\tzeta\r\n"
                              "endauto\r\n"
                              "[flags]\r\n");

            ReadFlagEquates(file.Path());

            Assert::AreEqual(6, dwFlagEquateCount1A38F0);
            Assert::AreEqual(1, EvaluateEquateValue(Mutable("alpha")));
            Assert::AreEqual(2, EvaluateEquateValue(Mutable("beta")));
            Assert::AreEqual(1, EvaluateEquateValue(Mutable("gamma")));
            Assert::AreEqual(0, EvaluateEquateValue(Mutable("delta")));
            Assert::AreEqual(0, EvaluateEquateValue(Mutable("epsilon")));
            Assert::AreEqual(1, EvaluateEquateValue(Mutable("zeta")));

            Assert::IsNull(rgFlagEquate1DED70[6].strName);
            Assert::IsTrue(bFlagEquateTableOpen1A38E0 == 1);

            CloseFlagEquateTable();

            bRtxTextMode1A5B44 = iTextMode;
        }
    };

    TEST_CLASS(IniTests)
    {
    public:
        TEST_METHOD(ReadIntReadsNumericValues)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_intv.ini",
                              "[system]\r\n"
                              "volume = 42\r\n");

            Assert::AreEqual(42, ReadIniFileInt(file.Path(), Mutable("system"), Mutable("volume")));

            ParseCloseFile();
        }

        TEST_METHOD(ReadIntReadsTrueAndFalseSpellings)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_boolv.ini",
                              "[system]\r\n"
                              "sound = TRUE\r\n"
                              "music = Off\r\n"
                              "voice = 7\r\n");

            char *strPath = file.Path();

            Assert::AreEqual(1, ReadIniFileInt(strPath, Mutable("system"), Mutable("sound")));
            Assert::AreEqual(0, ReadIniFileInt(strPath, Mutable("system"), Mutable("music")));
            Assert::AreEqual(7, ReadIniFileInt(strPath, Mutable("system"), Mutable("voice")));

            ParseCloseFile();
        }

        TEST_METHOD(ReadStringCanonicalizesTrueAndFalseValues)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_strv.ini",
                              "[system]\r\n"
                              "sound = yes\r\n"
                              "music = NO\r\n"
                              "name = cyrus\r\n");

            char *strPath = file.Path();

            Assert::AreEqual("1", ReadIniFileString(strPath, Mutable("system"), Mutable("sound")));
            Assert::AreEqual("0", ReadIniFileString(strPath, Mutable("system"), Mutable("music")));
            Assert::AreEqual("cyrus", ReadIniFileString(strPath, Mutable("system"), Mutable("name")));

            ParseCloseFile();
        }

        TEST_METHOD(ReadStringReturnsNothingForAMissingKeyOrSection)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_missv.ini",
                              "[system]\r\n"
                              "volume = 42\r\n");

            char *strPath = file.Path();

            Assert::IsNull(ReadIniFileString(strPath, Mutable("system"), Mutable("absent")));
            Assert::IsNull(ReadIniFileString(strPath, Mutable("absent"), Mutable("volume")));
            Assert::AreEqual(0, ReadIniFileInt(strPath, Mutable("absent"), Mutable("volume")));

            ParseCloseFile();
        }

        TEST_METHOD(ReadStringSearchesEverySectionOfThatName)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_dupv.ini",
                              "[system]\r\n"
                              "volume = 1\r\n"
                              "[system]\r\n"
                              "music = 2\r\n");

            char *strPath = file.Path();

            Assert::AreEqual("1", ReadIniFileString(strPath, Mutable("system"), Mutable("volume")));
            Assert::AreEqual("2", ReadIniFileString(strPath, Mutable("system"), Mutable("music")));

            ParseCloseFile();
        }

        TEST_METHOD(ReadValueListReadsEveryItemOfACommaSeparatedValue)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_listv.ini",
                              "[system]\r\n"
                              "levels = 1, 2, 3\r\n"
                              "flags = on, off\r\n"
                              "last = 1, on\r\n");

            char *strPath = file.Path();
            int iValues[8] = { 0 };

            Assert::AreEqual(3, ReadIniFileValueList(strPath, Mutable("system"), Mutable("levels"), iValues));
            Assert::AreEqual(1, iValues[0]);
            Assert::AreEqual(2, iValues[1]);
            Assert::AreEqual(3, iValues[2]);

            // Address: 0x0002C38E
            Assert::AreEqual(2, ReadIniFileValueList(strPath, Mutable("system"), Mutable("flags"), iValues));
            Assert::AreEqual(0, iValues[0]);
            Assert::AreEqual(0, iValues[1]);

            Assert::AreEqual(2, ReadIniFileValueList(strPath, Mutable("system"), Mutable("last"), iValues));
            Assert::AreEqual(1, iValues[0]);
            Assert::AreEqual(1, iValues[1]);

            ParseCloseFile();
        }

        TEST_METHOD(ReadIndexedReadsTheKeyedIndex)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_idxv.ini",
                              "[items]\r\n"
                              "weapon[0] = sword\r\n"
                              "weapon[1] = 17\r\n");

            char *strPath = file.Path();

            Assert::AreEqual("sword", ReadIniFileIndexedString(strPath, Mutable("items"), Mutable("weapon"), 0));
            Assert::AreEqual(17, ReadIniFileIndexedInt(strPath, Mutable("items"), Mutable("weapon"), 1));
            Assert::IsNull(ReadIniFileIndexedString(strPath, Mutable("items"), Mutable("weapon"), 2));

            ParseCloseFile();
        }

        TEST_METHOD(ReadIndexedValueListReadsEveryItemOfAKeyedIndex)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_idxlv.ini",
                              "[items]\r\n"
                              "weapon[3] = 5, 6\r\n");

            int iValues[8] = { 0 };
            int iCount = ReadIniFileIndexedValueList(file.Path(), Mutable("items"), Mutable("weapon"), 3, iValues);

            Assert::AreEqual(2, iCount);
            Assert::AreEqual(5, iValues[0]);
            Assert::AreEqual(6, iValues[1]);

            ParseCloseFile();
        }

        TEST_METHOD(IniReadCountCountsEveryLookup)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempTextFile file("rg_count.ini",
                              "[system]\r\n"
                              "volume = 42\r\n");

            char *strPath = file.Path();

            ParseCloseFile();
            iniReadCount = 0;

            ReadIniFileInt(strPath, Mutable("system"), Mutable("volume"));
            ReadIniFileString(strPath, Mutable("system"), Mutable("volume"));

            Assert::AreEqual(2, iniReadCount);

            ParseCloseFile();
        }

        TEST_METHOD(CanonicalizeTrueFalseStringMapsEverySpelling)
        {
            Assert::AreEqual("1", CanonicalizeTrueFalseString(Mutable("true")));
            Assert::AreEqual("1", CanonicalizeTrueFalseString(Mutable("YES")));
            Assert::AreEqual("1", CanonicalizeTrueFalseString(Mutable("On")));
            Assert::AreEqual("0", CanonicalizeTrueFalseString(Mutable("FALSE")));
            Assert::AreEqual("0", CanonicalizeTrueFalseString(Mutable("no")));
            Assert::AreEqual("0", CanonicalizeTrueFalseString(Mutable("OFF")));
            Assert::AreEqual("cyrus", CanonicalizeTrueFalseString(Mutable("cyrus")));
        }

        TEST_METHOD(ParseTrueFalseValueMapsEverySpellingAndEveryNumber)
        {
            Assert::AreEqual(1, ParseTrueFalseValue(Mutable("true")));
            Assert::AreEqual(1, ParseTrueFalseValue(Mutable("yes")));
            Assert::AreEqual(1, ParseTrueFalseValue(Mutable("ON")));
            Assert::AreEqual(0, ParseTrueFalseValue(Mutable("false")));
            Assert::AreEqual(0, ParseTrueFalseValue(Mutable("No")));
            Assert::AreEqual(0, ParseTrueFalseValue(Mutable("off")));
            Assert::AreEqual(17, ParseTrueFalseValue(Mutable("17")));
            Assert::AreEqual(0, ParseTrueFalseValue(Mutable("")));
            Assert::AreEqual(0, ParseTrueFalseValue(nullptr));
        }

        TEST_METHOD(GuardAndParseSkipsLeadingControlCharacters)
        {
            Assert::AreEqual(5, GuardAndParseTrueFalseValue(Mutable("\n\t 5")));
            Assert::AreEqual(0, GuardAndParseTrueFalseValue(Mutable("\n\t")));
        }

        TEST_METHOD(FormattedStringFormatsIntoTheSharedBuffer)
        {
            Assert::AreEqual("weapon[7]", FormattedString(Mutable("%s[%d]"), Mutable("weapon"), 7));
        }
    };

    TEST_CLASS(FileIoTests)
    {
    public:
        TEST_METHOD(FileSizeReportsTheByteCountAndRestoresThePosition)
        {
            TempTextFile file("rg_size.ini", "0123456789");

            FILE *opened = fopenRedguard(file.Path(), Mutable("rb"));

            Assert::IsNotNull(opened);
            Assert::AreEqual(1, GetOpenFileCount());

            fseek(opened, 3, SEEK_SET);

            Assert::AreEqual(10, FileSize(opened));
            Assert::AreEqual(3L, ftell(opened));

            CloseFile(opened);
            Assert::AreEqual(0, GetOpenFileCount());
        }

        TEST_METHOD(FileExistsDetectsPresentAndMissingFiles)
        {
            TempTextFile file("rg_exist.ini", "0123456789");

            Assert::IsTrue(FileExists(file.Path()) != 0);
            Assert::IsFalse(FileExists(Mutable("rg_absent.ini")) != 0);
        }

        TEST_METHOD(ReadBlockReadsTheWholeBlock)
        {
            TempTextFile file("rg_block.ini", "0123456789");
            char buffer[16] = { 0 };

            FILE *opened = fopenRedguard(file.Path(), Mutable("rb"));
            char *pbRead = ReadBlock(buffer, 10, opened);

            Assert::IsTrue(pbRead == buffer);
            Assert::IsTrue(memcmp("0123456789", buffer, 10) == 0);

            CloseFile(opened);
        }

        TEST_METHOD(WriteBlockWritesTheWholeBlock)
        {
            TempTextFile file("rg_writ.ini", "0123456789");
            char buffer[16] = { 0 };

            FILE *opened = fopenRedguard(file.Path(), Mutable("wb"));
            char *pbWritten = WriteBlock(Mutable("0123456789"), 10, opened);

            Assert::IsTrue(pbWritten != nullptr);

            CloseFile(opened);

            opened = fopenRedguard(file.Path(), Mutable("rb"));
            Assert::IsTrue(ReadBlock(buffer, 10, opened) == buffer);
            Assert::IsTrue(memcmp("0123456789", buffer, 10) == 0);
            CloseFile(opened);
        }

        TEST_METHOD(WriteBlockReportsAShortWrite)
        {
            TempTextFile file("rg_short.ini", "0123456789");

            FILE *opened = fopenRedguard(file.Path(), Mutable("rb"));

            Assert::IsTrue(WriteBlock(Mutable("x"), 1, opened) == nullptr);

            CloseFile(opened);
        }

        TEST_METHOD(FindStringInFileReportsTheOffsetOfTheText)
        {
            TempTextFile file("rg_find.ini", "abcDEFghi");

            Assert::AreEqual(3, FindStringInFile(file.Path(), Mutable("DEF"), 3));
            Assert::AreEqual(0, FindStringInFile(file.Path(), Mutable("abc"), 3));
            Assert::AreEqual(6, FindStringInFile(file.Path(), Mutable("ghi"), 3));
            Assert::AreEqual(-1, FindStringInFile(file.Path(), Mutable("XYZ"), 3));

            Assert::AreEqual(7, FindStringInFile(file.Path(), Mutable("hi"), 2));
            Assert::AreEqual(0, GetOpenFileCount());
        }

        TEST_METHOD(FindStringInFileReportsAMissingFile)
        {
            Assert::AreEqual(-1, FindStringInFile(Mutable("rg_absent.ini"), Mutable("abc"), 3));
            Assert::AreEqual(0, GetOpenFileCount());
        }

        TEST_METHOD(FileSearchReportsTheNamesMatchingItsSpec)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempSearchDirectory directory("rgsearch", { "RG_FOUND.TSG", "RG_OTHER.DAT" });
            std::string strSpec = std::string(directory.Path()) + "\\*.TSG";

            StartFileSearch(const_cast<char *>(strSpec.c_str()));

            std::vector<std::string> matchedNames;
            char *strName;

            while ((strName = NextFileName()) != nullptr)
            {
                matchedNames.push_back(strName);
            }

            ClearSearchChain();

            Assert::AreEqual(1, (int)matchedNames.size());
            Assert::IsTrue(strstr(matchedNames[0].c_str(), "RG_FOUND.TSG") != nullptr,
                L"The search did not report the file of the extension its spec asked for.");
        }

        TEST_METHOD(FileSearchReportsNothingWhenTheDirectoryHoldsNoMatchingName)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TempSearchDirectory directory("rgsearchempty", { "RG_OTHER.DAT" });
            std::string strSpec = std::string(directory.Path()) + "\\*.TSG";

            StartFileSearch(const_cast<char *>(strSpec.c_str()));
            char *strName = NextFileName();
            ClearSearchChain();

            Assert::IsNull(strName);
        }

        TEST_METHOD(FileSearchWalksARelativeDirectorySpec)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            char strRunningDirectory[MAX_PATH];
            GetCurrentDirectoryA(MAX_PATH, strRunningDirectory);

            std::string strSearchDirectory = std::string(strRunningDirectory) + "\\rgmaps";
            std::string strFilePath = strSearchDirectory + "\\RG_RELATIVE.TSG";

            CreateDirectoryA(strSearchDirectory.c_str(), nullptr);

            FILE *file = nullptr;
            if (fopen_s(&file, strFilePath.c_str(), "wb") == 0 && file != nullptr)
            {
                fwrite("0123456789", 1, 10, file);
                fclose(file);
            }

            std::string strSpec = "rgmaps\\*.TSG";

            StartFileSearch(const_cast<char *>(strSpec.c_str()));

            std::vector<std::string> matchedNames;
            char *strName;

            while ((strName = NextFileName()) != nullptr)
            {
                matchedNames.push_back(strName);
            }

            ClearSearchChain();

            DeleteFileA(strFilePath.c_str());
            RemoveDirectoryA(strSearchDirectory.c_str());

            Assert::AreEqual(1, (int)matchedNames.size());
            Assert::IsTrue(strstr(matchedNames[0].c_str(), "RG_RELAT.TSG") != nullptr,
                L"The relative search did not answer the 8.3 name of the file of the directory it names.");
        }
    };

    TEST_CLASS(WatcomFileTests)
    {
    public:
        TEST_METHOD(ShortPathTruncatesTheBaseToEightAndTheExtensionToThree)
        {
            char strShortPath[64] = { 0 };

            Assert::IsTrue(WatcomDosShortPath("SYSTEM\\MM_SLIDER.GXA", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "SYSTEM\\MM_SLIDE.GXA") == 0);

            Assert::IsTrue(WatcomDosShortPath("REDGUARD\\THEQUICKBROWNFOX.JUMP", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "REDGUARD\\THEQUICK.JUM") == 0);

            Assert::IsTrue(WatcomDosShortPath("TOOLONGNAMEWITHOUTANEXTENSION", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "TOOLONGN") == 0);
        }

        TEST_METHOD(ShortPathUpperCasesTheNameAndKeepsTheDirectory)
        {
            char strShortPath[64] = { 0 };

            Assert::IsTrue(WatcomDosShortPath("system\\mm_slider.gxa", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "system\\MM_SLIDE.GXA") == 0);

            Assert::IsTrue(WatcomDosShortPath("D:\\data\\file.dat", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "D:\\data\\FILE.DAT") == 0);

            Assert::IsTrue(WatcomDosShortPath("SAVEGAME.SLOT.1", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "SAVEGAME.1") == 0);
        }

        TEST_METHOD(ShortPathLeavesAnEightThreeNameUnchanged)
        {
            char strShortPath[64] = { 0 };

            Assert::IsTrue(WatcomDosShortPath("~ZAPR~A~.TMP", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "~ZAPR~A~.TMP") == 0);

            Assert::IsTrue(WatcomDosShortPath("REDGUARD.CHT", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "REDGUARD.CHT") == 0);

            Assert::IsTrue(WatcomDosShortPath("SAVEGAME", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "SAVEGAME") == 0);
        }

        TEST_METHOD(ShortPathKeepsAPathThatNamesNoFile)
        {
            char strShortPath[64] = { 0 };

            Assert::IsTrue(WatcomDosShortPath("C:\\", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "C:\\") == 0);

            Assert::IsTrue(WatcomDosShortPath("D:\\GAMES\\REDGUARD\\", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "D:\\GAMES\\REDGUARD\\") == 0);

            Assert::IsTrue(WatcomDosShortPath(".", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, ".") == 0);

            Assert::IsTrue(WatcomDosShortPath("..", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "..") == 0);

            Assert::IsTrue(WatcomDosShortPath("D:\\GAMES\\..", strShortPath, sizeof(strShortPath)) == strShortPath);
            Assert::IsTrue(strcmp(strShortPath, "D:\\GAMES\\..") == 0);
        }

        TEST_METHOD(ShortPathReportsANameThatDoesNotFitTheBuffer)
        {
            char strFitBuffer[20] = { 0 };
            char strSmallBuffer[19] = { 0 };

            Assert::IsTrue(WatcomDosShortPath("SYSTEM\\MM_SLIDER.GXA", strFitBuffer, sizeof(strFitBuffer)) == strFitBuffer);
            Assert::IsTrue(strcmp(strFitBuffer, "SYSTEM\\MM_SLIDE.GXA") == 0);
            Assert::IsTrue(WatcomDosShortPath("SYSTEM\\MM_SLIDER.GXA", strSmallBuffer, sizeof(strSmallBuffer)) == nullptr);
        }

        TEST_METHOD(FopenOpensTheFileTheShortenedNameNames)
        {
            TempTextFile file("rg_short.gxa", "0123456789");
            std::string strLongPath = InSameDirectoryAs(file.Path(), "rg_shorter.gxaa");
            char buffer[16] = { 0 };

            FILE *opened = watcom_fopen(strLongPath.c_str(), "rb");

            Assert::IsNotNull(opened);

            if (opened != nullptr)
            {
                Assert::AreEqual(static_cast<size_t>(10), fread(buffer, 1, 10, opened));
                Assert::IsTrue(memcmp("0123456789", buffer, 10) == 0);
                fclose(opened);
            }
        }

        TEST_METHOD(AccessReportsTheFileTheShortenedNameNames)
        {
            TempTextFile file("rg_short.gxa", "0123456789");

            Assert::AreEqual(0, watcom_access(InSameDirectoryAs(file.Path(), "rg_shorter.gxaa").c_str(), 0));
            Assert::AreEqual(-1, watcom_access(InSameDirectoryAs(file.Path(), "rg_absent.gxaa").c_str(), 0));
        }

        TEST_METHOD(FopenRedguardOpensTheFileTheShortenedNameNames)
        {
            TempTextFile file("rg_short.gxa", "0123456789");
            std::string strLongPath = InSameDirectoryAs(file.Path(), "rg_shorter.gxaa");

            FILE *opened = fopenRedguard(Mutable(strLongPath.c_str()), Mutable("rb"));

            Assert::IsNotNull(opened);
            Assert::AreEqual(1, GetOpenFileCount());

            if (opened != nullptr)
            {
                Assert::AreEqual(10, FileSize(opened));
                CloseFile(opened);
            }

            Assert::AreEqual(0, GetOpenFileCount());
            Assert::IsTrue(FileExists(Mutable(strLongPath.c_str())) != 0);
        }

    private:
        static std::string InSameDirectoryAs(const char *strPath, const char *strName)
        {
            std::string fullPath(strPath);
            size_t iSeparator = fullPath.find_last_of("\\/:");

            if (iSeparator == std::string::npos)
            {
                return std::string(strName);
            }

            return fullPath.substr(0, iSeparator + 1) + strName;
        }
    };

    TEST_CLASS(SystemTests)
    {
    public:
        TEST_METHOD(MakeArtPathPrefixesTheArtDirectoryToTheUpperFileNameAndExtension)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FxArtPathScope artPath("FXART\\");

            Assert::IsTrue(strcmp(MakeArtPath(Mutable("REDGUARD.COL")), "FXART\\REDGUARD.COL") == 0);

            Assert::IsTrue(strcmp(MakeArtPath(Mutable("D:\\PATH\\SUB\\ARTFILE.3D")), "FXART\\ARTFILE.3D") == 0);

            Assert::IsTrue(strcmp(MakeArtPath(Mutable("redguard.col")), "FXART\\REDGUARD.COL") == 0);

            Assert::IsTrue(strcmp(MakeArtPath(Mutable("ARTFILE")), "FXART\\ARTFILE") == 0);
        }

        TEST_METHOD(MakeArtPathRotatesThroughItsPathBuffers)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FxArtPathScope artPath("FXART\\");

            char *strFirst = MakeArtPath(Mutable("A.COL"));
            char *strSecond = MakeArtPath(Mutable("B.COL"));

            Assert::IsTrue(strFirst != strSecond);
            Assert::IsTrue(strcmp(strFirst, "FXART\\A.COL") == 0);
            Assert::IsTrue(strcmp(strSecond, "FXART\\B.COL") == 0);
        }
    };

    TEST_CLASS(VersionTests)
    {
    public:
        TEST_METHOD(CompareVersionNumbersComparesTheMinorPart)
        {
            Assert::AreEqual(0, CompareVersionNumbers(Mutable("1.0"), Mutable("1.0")));
            Assert::AreEqual(1, CompareVersionNumbers(Mutable("1.1"), Mutable("1.0")));
            Assert::AreEqual(-1, CompareVersionNumbers(Mutable("1.0"), Mutable("1.1")));
        }

        TEST_METHOD(CompareVersionNumbersComparesTheMajorPartFirst)
        {
            Assert::AreEqual(1, CompareVersionNumbers(Mutable("2.0"), Mutable("1.9")));
            Assert::AreEqual(-1, CompareVersionNumbers(Mutable("1.9"), Mutable("2.0")));
        }

        TEST_METHOD(CompareVersionNumbersReadsAMissingMinorPartAsZero)
        {
            Assert::AreEqual(0, CompareVersionNumbers(Mutable("1"), Mutable("1.0")));
            Assert::AreEqual(-1, CompareVersionNumbers(Mutable("1"), Mutable("1.1")));
        }

        TEST_METHOD(CompareVersionNumbersReadsAnEmptyNumberAsVersionOne)
        {
            Assert::AreEqual(0, CompareVersionNumbers(Mutable(""), Mutable("1.0")));
            Assert::AreEqual(1, CompareVersionNumbers(Mutable("2.0"), Mutable("")));
        }
    };

    TEST_CLASS(MemoryTests)
    {
    public:
        TEST_METHOD(AllocateAndFreeWithAGuardArea)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(8);
            SetMemoryFillPattern(0);

            size_t before = GetAllocationCount();
            char *block = static_cast<char*>(AllocateMemory(16));

            Assert::IsNotNull(block);
            Assert::AreEqual(before + 1, GetAllocationCount());

            memset(block, 0x55, 16);
            FreeMemory(block);

            SetMemoryGuardSize(0);
        }

        TEST_METHOD(DamagedGuardAreaIsReportedAndTheBlockIsLeftAlone)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            ReportExpectedOutput("Expected output: 'FreeMemory: guard area damaged at <address>' on stderr.");
            ReportExpectedOutput("This test damages the guard area on purpose, so that report is the behaviour under test, not a failure.");

            SetMemoryGuardSize(8);
            SetMemoryFillPattern(0);

            char *block = static_cast<char*>(AllocateMemory(16));

            Assert::IsNotNull(block);

            block[-1] = 0x7f;
            FreeMemory(block);

            block[-1] = 16;
            FreeMemory(block);

            SetMemoryGuardSize(0);
        }

        TEST_METHOD(GuardSizeZeroAllocatesWithoutAGuardArea)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);

            size_t before = GetAllocationCount();
            char *block = static_cast<char*>(AllocateMemory(16));

            Assert::IsNotNull(block);
            Assert::AreEqual(before, GetAllocationCount());

            memset(block, 0x55, 16);
            FreeMemory(block);
        }
    };

    TEST_CLASS(DiskTests)
    {
    public:
        TEST_METHOD(OpenDiskSystemBuildsTheFileChainAndFourWindows)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);
            CloseDiskSystem();

            SetMemoryGuardSize(8);
            SetMemoryFillPattern(0);

            size_t before = GetAllocationCount();
            OpenDiskSystem(0);

            Assert::AreEqual(before + 24, GetAllocationCount());
            Assert::AreEqual(1, bDiskSystemActive);
            Assert::AreEqual(4, i32BitBufferCount);
            Assert::AreEqual(0, iDiskSystemFlags);
            Assert::AreEqual(0, GetOpenFileCount());

            int iCount = 0;
            for (tFileBlock *pBlock = pvFileChain; pBlock != 0; pBlock = pBlock->pNext)
            {
                Assert::AreEqual(iCount, static_cast<int>(pBlock->chIndex));
                Assert::IsNull(pBlock->file);
                Assert::AreEqual(iCount < 4 ? 1 : 0, pBlock->pvBuffer != 0 ? 1 : 0);
                iCount++;
            }

            Assert::AreEqual(24, iCount);

            CloseDiskSystem();

            Assert::IsNull(pvFileChain);
            Assert::AreEqual(0, i32BitBufferCount);
            Assert::AreEqual(0, iRegistryHits);
            Assert::AreEqual(0, GetOpenFileCount());

            Assert::AreEqual(1, bDiskSystemActive);

            SetMemoryGuardSize(0);
        }

        TEST_METHOD(CloseFileFreesTheDiskWindowTheHandleOpenedOn)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);
            CloseDiskSystem();
            OpenDiskSystem(0);

            TempTextFile file("rg_win.gxa", "0123456789");

            for (int i = 0; i < 25; i++)
            {
                FILE *opened = fopenRedguard(file.Path(), Mutable("rb"));

                Assert::IsNotNull(opened);
                Assert::AreEqual(1, GetOpenFileCount());
                Assert::IsNotNull(pvFileChain->file);

                CloseFile(opened);

                Assert::AreEqual(0, GetOpenFileCount());
                Assert::IsNull(pvFileChain->file);
            }

            CloseDiskSystem();
        }

        TEST_METHOD(OpenDiskSystemReadsTheCurrentPathWhenThePathBufferIsNotEmpty)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);

            pvDiskPath[0] = 0;
            OpenDiskSystem(0);
            Assert::AreEqual(0, static_cast<int>(pvDiskPath[0]));

            pvDiskPath[0] = 'x';
            pvDiskPath[1] = 0;
            OpenDiskSystem(0);

            size_t iLength = strlen(pvDiskPath);
            Assert::IsTrue(iLength > 1);
            Assert::AreEqual(static_cast<int>('\\'), static_cast<int>(pvDiskPath[iLength - 1]));

            CloseDiskSystem();
        }

        TEST_METHOD(CloseDiskSystemReleasesTheRegistryChain)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetMemoryGuardSize(0);
            OpenDiskSystem(0);

            tRegistryBlock *pFirst = static_cast<tRegistryBlock*>(AllocateMemory(sizeof(tRegistryBlock)));
            tRegistryBlock *pSecond = static_cast<tRegistryBlock*>(AllocateMemory(sizeof(tRegistryBlock)));
            pFirst->pNext = pSecond;
            pFirst->strFileSpec = static_cast<char*>(AllocateMemory(16));
            pFirst->strArchivePath = 0;
            pSecond->pNext = 0;
            pSecond->strFileSpec = 0;
            pSecond->strArchivePath = static_cast<char*>(AllocateMemory(16));
            pvRegistryChain = pFirst;

            CloseDiskSystem();

            Assert::IsNull(pvRegistryChain);
        }
    };

    TEST_CLASS(PcCapsTests)
    {
    public:
        static void Trace(const char *strFormat, ...)
        {
            char strLine[512];
            va_list args;

            va_start(args, strFormat);
            vsnprintf_s(strLine, sizeof(strLine), _TRUNCATE, strFormat, args);
            va_end(args);

            Logger::WriteMessage(strLine);
            Logger::WriteMessage("\n");
        }
        TEST_METHOD(GetPcCapsStructureFillsTheHardwareReport)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            PcCapsStructure *caps = (PcCapsStructure *)GetPcCapsStructure(0);

            Trace("CPU type %d, coprocessor %d, measured %d MHz, standard %d MHz, report '%s'",
                caps->iCpuType, caps->bMathCoprocessor, caps->iMeasuredSpeedMhz, caps->iStandardSpeedMhz, caps->strCpuReport);
            Trace("Host clock %d MHz, gate window ticks %d", Dos_GetCpuMhz(), _CPU_ticks(caps->iCpuType));
            Trace("SVGA type %d, report '%s'", caps->bSvgaType, caps->strSvgaReport);
            Trace("OS type %d, report '%s', DOS version %d.%d",
                caps->bOperatingSystemType, caps->strOperatingSystem, (caps->wDosVersion >> 8) & 0xFF, caps->wDosVersion & 0xFF);
            Trace("DPMI present %d version %d.%d base 0x%X granularity %d",
                caps->bDpmiPresent, caps->bDpmiMajorVersion, caps->bDpmiMinorVersion, caps->dwDpmiLinearBlockBase, caps->dwDpmiLinearGranularity);
            Trace("Drive %c, directory '%s', %d fixed drives, %d present floppies, verify 0x%02X/0x%02X",
                caps->bCurrentDrive + 64, caps->strCurrentDirectory, caps->bFixedDriveCount, caps->bFloppyPresentCount,
                caps->bVerifyStatusDrive80, caps->bVerifyStatusDrive81);
            Trace("Mouse %d/%d, PS/2 %d, joystick %d state %d, redirector %d, country %d, equipment coprocessor %d serial %d floppy %d",
                caps->bMouseDriverPresent, caps->bMouseDriverPresentAgain, caps->bNoPs2Mouse, caps->bJoystickPresent,
                caps->bJoystickState, caps->bNetworkRedirectorPresent, caps->bCountryCode,
                caps->bBiosCoprocessor, caps->bSerialPortCount, caps->bFloppyDriveCount);
            Trace("Caps lock %d num lock %d scroll lock %d, date %04d-%02d-%02d weekday %d, time %02d:%02d:%02d",
                caps->bCapsLockFlag, caps->bNumLockFlag, caps->bScrollLockFlag,
                caps->wDateYear, caps->bDateMonth, caps->bDateDay, caps->bDateWeekday,
                caps->bTimeHour, caps->bTimeMinute, caps->bTimeSecond);
            Trace("Real mode vectors %u %u %u %u %u, INT 8 %X:%X, INT 9 %X:%X",
                caps->rgwRealModeVectors[0], caps->rgwRealModeVectors[1], caps->rgwRealModeVectors[2],
                caps->rgwRealModeVectors[3], caps->rgwRealModeVectors[4],
                caps->wInt8Segment, caps->dwInt8Offset, caps->wInt9Segment, caps->dwInt9Offset);

            Assert::IsTrue(caps == &gsPcCapsStructure);

            Assert::IsTrue(caps->strCpuReport[0] != 0);
            Assert::IsTrue(strstr(caps->strCpuReport, "MHZ") != 0);
            Assert::IsTrue(caps->iMeasuredSpeedMhz > 0);
            Assert::IsTrue(caps->iStandardSpeedMhz > 0);
            Assert::IsTrue(caps->bMathCoprocessor != 0);

            Assert::IsTrue(caps->strOperatingSystem[0] != 0);
            Assert::AreEqual(0x070A, static_cast<int>(caps->wDosVersion));
            Assert::AreEqual(4, static_cast<int>(caps->bOperatingSystemType));
            Assert::AreEqual(std::string("WINDOWS 95/NT"), std::string(caps->strOperatingSystem));

            Assert::AreEqual(1, static_cast<int>(caps->bDpmiPresent));
            Assert::AreEqual(1, static_cast<int>(caps->bDpmiMajorVersion));
            Assert::AreEqual(0, static_cast<int>(caps->bDpmiMinorVersion));

            Assert::AreEqual(1, static_cast<int>(caps->bMouseDriverPresent));
            Assert::AreEqual(1, static_cast<int>(caps->bMouseDriverPresentAgain));
            Assert::AreEqual(0, static_cast<int>(caps->bNoPs2Mouse));
            Assert::AreEqual(1, static_cast<int>(caps->bCountryCode));
            Assert::AreEqual(0, static_cast<int>(caps->bNetworkRedirectorPresent));

            Assert::AreEqual(1, static_cast<int>(caps->bJoystickPresent));
            Assert::AreEqual(0, static_cast<int>(caps->bJoystickState));

            Assert::AreEqual(0, static_cast<int>(caps->bFloppyPresentCount));
            Assert::AreEqual(0, static_cast<int>(caps->bFloppyDrivePresent));
            Assert::AreEqual(0x20, static_cast<int>(caps->bVerifyStatusDrive80));
            Assert::AreEqual(0x20, static_cast<int>(caps->bVerifyStatusDrive81));

            Assert::AreEqual(1, static_cast<int>(caps->bBiosCoprocessor));
            Assert::AreEqual(0, static_cast<int>(caps->bSerialPortCount));
            Assert::AreEqual(0, static_cast<int>(caps->bFloppyDriveCount));

            Assert::AreEqual(0x40, static_cast<int>(caps->bCapsLockFlag));
            Assert::AreEqual(0, static_cast<int>(caps->bNumLockFlag));
            Assert::AreEqual(0, static_cast<int>(caps->bScrollLockFlag));

            Assert::AreEqual(0, static_cast<int>(caps->bSvgaType));
            Assert::AreEqual(std::string(""), std::string(caps->strSvgaReport));

            Assert::IsTrue(caps->bCurrentDrive >= 1 && caps->bCurrentDrive <= 26);
            Assert::IsTrue(caps->strCurrentDirectory[0] != 0);
            Assert::IsTrue(caps->bFixedDriveCount > 0);

            Assert::IsTrue(caps->wDateYear >= 2020 && caps->wDateYear <= 2099);
            Assert::IsTrue(caps->bDateMonth >= 1 && caps->bDateMonth <= 12);
            Assert::IsTrue(caps->bDateDay >= 1 && caps->bDateDay <= 31);
            Assert::IsTrue(caps->bDateWeekday <= 6);
            Assert::IsTrue(caps->bTimeHour <= 23 && caps->bTimeMinute <= 59 && caps->bTimeSecond <= 59);

            for (int iIndex = 0; iIndex < 5; iIndex++)
            {
                Assert::AreEqual(0, static_cast<int>(caps->rgwRealModeVectors[iIndex]));
            }

            Assert::AreEqual(0, caps->dwInt8Offset);
            Assert::AreEqual(0, static_cast<int>(caps->wInt8Segment));
            Assert::AreEqual(0, caps->dwInt9Offset);
            Assert::AreEqual(0, static_cast<int>(caps->wInt9Segment));
        }

        TEST_METHOD(GetPcCapsStructureReportsTheSvgaCardFromTheVideoRom)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            std::vector<unsigned char> rgRom(4800, 0x00);
            const char *strVendor = "TSENG";
            const char *strModel = "SPEEDSTAR 24";
            memcpy(&rgRom[100], strVendor, strlen(strVendor));
            memcpy(&rgRom[2000], strModel, strlen(strModel));

            Dos_SetVideoRom(rgRom.data(), static_cast<int>(rgRom.size()));
            Dos_SetPs2DeviceId(0);

            PcCapsStructure *caps = (PcCapsStructure *)GetPcCapsStructure(0);
            Trace("SVGA type %d, report '%s', no PS/2 mouse %d", caps->bSvgaType, caps->strSvgaReport, caps->bNoPs2Mouse);

            Dos_SetVideoRom(0, 0);
            Dos_SetPs2DeviceId(1);

            Assert::AreEqual(1, static_cast<int>(caps->bNoPs2Mouse));
            Assert::AreEqual(7, static_cast<int>(caps->bSvgaType));
            Assert::AreEqual(std::string("TSENG LABS, SPEEDSTAR 24"), std::string(caps->strSvgaReport));
        }

        TEST_METHOD(GetPcCapsStructureReportsTheGenericSvgaCard)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Dos_SetVideoRom(0, 0);
            Dos_SetPs2DeviceId(0);

            PcCapsStructure *caps = (PcCapsStructure *)GetPcCapsStructure(0);
            Trace("SVGA type %d, report '%s'", caps->bSvgaType, caps->strSvgaReport);

            Dos_SetPs2DeviceId(1);

            Assert::AreEqual(1, static_cast<int>(caps->bNoPs2Mouse));
            Assert::AreEqual(0, static_cast<int>(caps->bSvgaType));
            Assert::AreEqual(std::string("GENERIC SVGA, GENERIC SGVA"), std::string(caps->strSvgaReport));
        }

        TEST_METHOD(GetPcCapsStructureSnapsTheMeasuredClock)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            PcCapsStructure *caps = (PcCapsStructure *)GetPcCapsStructure(0);
            int iMeasured = caps->iMeasuredSpeedMhz;
            int iStandard = caps->iStandardSpeedMhz;

            Trace("Measured %d MHz, standard %d MHz", iMeasured, iStandard);

            Assert::IsTrue(iStandard >= iMeasured);

            Assert::IsTrue(iStandard - iMeasured <= 100);
        }
    };

    TEST_CLASS(TablesTests)
    {
    public:
        TEST_METHOD(GenerateTablesBuildsTheSineTableForTheWholeCircle)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            GenerateTables();

            Assert::AreEqual(0, rgaiSinTable[0]);
            Assert::AreEqual(65536, rgaiSinTable[512]);

            for (int iAngle = 0; iAngle < SIN_ANGLE_COUNT; iAngle++)
            {
                int iExpected = static_cast<int>(sin((double)iAngle * 3.141592654 * 0.0009765625) * 65536.0);

                Assert::IsTrue(iExpected >= 0);
                Assert::AreEqual(iExpected, rgaiSinTable[iAngle]);
            }

            for (int iAngle = 1; iAngle < SIN_ANGLE_COUNT; iAngle++)
            {
                Assert::AreEqual(-rgaiSinTable[iAngle], rgaiSinTable[SIN_TABLE_SIZE - iAngle]);
                Assert::IsTrue(rgaiSinTable[SIN_TABLE_SIZE - iAngle] <= 0);
            }

            Assert::AreEqual(0, rgaiSinTable[SIN_ANGLE_COUNT]);
        }

        TEST_METHOD(GenerateTablesSineTableIsSymmetricAboutTheQuarterTurn)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            GenerateTables();

            for (int iAngle = 1; iAngle < 512; iAngle++)
            {
                int iDifference = rgaiSinTable[iAngle] - rgaiSinTable[SIN_ANGLE_COUNT - iAngle];

                Assert::IsTrue(iDifference <= 1 && iDifference >= -1);
            }
        }

        TEST_METHOD(GenerateTablesShiftsTheFirstHalfOfTheSineTable)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            GenerateTables();

            Assert::AreEqual(0, rgaiSinTableShifted[0]);
            Assert::AreEqual(256, rgaiSinTableShifted[512]);

            for (int iAngle = 0; iAngle < SIN_ANGLE_COUNT; iAngle++)
            {
                int iExpected = static_cast<int>(sin((double)iAngle * 3.141592654 * 0.0009765625) * 65536.0) >> 8;

                Assert::AreEqual(iExpected, rgaiSinTableShifted[iAngle]);
            }

            for (int iAngle = SIN_ANGLE_COUNT; iAngle < SIN_TABLE_SIZE; iAngle++)
            {
                Assert::AreEqual(0, rgaiSinTableShifted[iAngle]);
            }
        }

        TEST_METHOD(GenerateTablesBuildsTheTangentTableInAngleUnits)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            GenerateTables();

            Assert::AreEqual(0, rgaiAtanTable[0]);
            Assert::AreEqual(255, rgaiAtanTable[ATAN_SLOPE_COUNT - 1]);

            for (int iSlope = 0; iSlope < ATAN_SLOPE_COUNT; iSlope++)
            {
                int iExpected = static_cast<int>(atan((double)iSlope * 0.001953125) * 65536.0 / 3.141592654) >> 6;

                Assert::AreEqual(iExpected, rgaiAtanTable[iSlope]);
            }

            for (int iSlope = 1; iSlope < ATAN_SLOPE_COUNT; iSlope++)
            {
                Assert::IsTrue(rgaiAtanTable[iSlope] >= rgaiAtanTable[iSlope - 1]);
            }

            Assert::AreEqual(rgaiAtanTable[ATAN_SLOPE_COUNT - 1], rgaiAtanTable[ATAN_SLOPE_COUNT - 2]);
        }

        TEST_METHOD(GenerateDivideTableBuildsTheReciprocalTable)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            GenerateDivideTable();

            Assert::AreEqual(0, rgaiDivideTable[0]);
            Assert::AreEqual(32768, rgaiDivideTable[1]);
            Assert::AreEqual(256, rgaiDivideTable[128]);
            Assert::AreEqual(8, rgaiDivideTable[DIVIDE_TABLE_SIZE - 1]);

            for (int iDivisor = 1; iDivisor < DIVIDE_TABLE_SIZE; iDivisor++)
            {
                Assert::AreEqual(static_cast<int32_t>(0x8000u / (uint32_t)iDivisor), rgaiDivideTable[iDivisor]);
            }
        }
    };

    static const char *const strCombatIniForTests =
        "[misc]\r\n"
        "max_taunts = 4\r\n"
        "sword_clank_1 = 57\r\n"
        "sword_clank_2 = 58\r\n"
        "non_engaged_spacing = 500\r\n"
        "in_combat_threshold = 200\r\n"
        "[attack00]\r\n"
        "type = 0\r\n"
        "arc = 64\r\n"
        "arc_center = 0\r\n"
        "min_range = 12001\r\n"
        "max_range = 20000\r\n"
        "first_collide_frame = 0\r\n"
        "collide_duration = 2\r\n"
        "first_defend_frame = 3\r\n"
        "defend_duration = 7\r\n"
        "damage = 10\r\n"
        "force = 5\r\n"
        "defense = 1\r\n"
        "col_vertex = 0\r\n"
        "col_sphere_size = 0\r\n"
        "animation = 5\r\n"
        "elevation = 0\r\n"
        "[attack01]\r\n"
        "type = 2\r\n"
        "num_attacks = 2\r\n"
        "attack00 = 2\r\n"
        "attack01 = 3\r\n"
        "arc = 128\r\n"
        "arc_center = 8\r\n"
        "min_range = 100\r\n"
        "max_range = 30000\r\n"
        "first_collide_frame = 1\r\n"
        "collide_duration = 2\r\n"
        "first_defend_frame = 2\r\n"
        "defend_duration = 3\r\n"
        "damage = 3\r\n"
        "force = 4\r\n"
        "defense = 5\r\n"
        "col_vertex = 6\r\n"
        "col_sphere_size = 7\r\n"
        "animation = 9\r\n"
        "elevation = 1\r\n"
        "[attack02]\r\n"
        "type = 3\r\n"
        "arc = 32\r\n"
        "arc_center = 4\r\n"
        "min_range = 100\r\n"
        "max_range = 35000\r\n"
        "first_collide_frame = 7\r\n"
        "collide_duration = 3\r\n"
        "first_defend_frame = 1\r\n"
        "defend_duration = 2\r\n"
        "damage = 10\r\n"
        "force = 5\r\n"
        "defense = 1\r\n"
        "col_vertex = 0\r\n"
        "col_sphere_size = 16\r\n"
        "animation = 3\r\n"
        "elevation = 2\r\n"
        "[attack03]\r\n"
        "type = 0\r\n"
        "arc = 16\r\n"
        "arc_center = 0\r\n"
        "min_range = 50\r\n"
        "max_range = 40000\r\n"
        "first_collide_frame = 2\r\n"
        "collide_duration = 4\r\n"
        "first_defend_frame = 1\r\n"
        "defend_duration = 2\r\n"
        "damage = 7\r\n"
        "force = 2\r\n"
        "defense = 1\r\n"
        "col_vertex = 0\r\n"
        "col_sphere_size = 0\r\n"
        "animation = 4\r\n"
        "elevation = 0\r\n"
        "[defend00]\r\n"
        "min_range = 0\r\n"
        "max_range = 45000\r\n"
        "first_collide_frame = 0\r\n"
        "collide_duration = 5\r\n"
        "arc = 128\r\n"
        "animation = 1\r\n"
        "[defend01]\r\n"
        "min_range = 10\r\n"
        "max_range = 30000\r\n"
        "first_collide_frame = 2\r\n"
        "collide_duration = 4\r\n"
        "arc = 256\r\n"
        "animation = 2\r\n"
        "[taunt00]\r\n"
        "type = 10\r\n"
        "rtx_label = &004\r\n"
        "animation = 0\r\n"
        "[taunt02]\r\n"
        "type = 11\r\n"
        "rtx_label = &012\r\n"
        "animation = 3\r\n";

    class CombatFixture
    {
    public:
        CombatFixture(const char *strIniContents)
            : file("combat.ini", strIniContents)
        {
            char strDirectory[MAX_PATH];

            GetCurrentDirectoryA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            previousDirectory = strDirectory;

            GetTempPathA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            SetCurrentDirectoryA(strDirectory);

            ParseCloseFile();
            OpenCombatSystem();
        }

        ~CombatFixture()
        {
            DeinitializeCombatSystem();
            ParseCloseFile();
            SetCurrentDirectoryA(previousDirectory.c_str());
        }

    private:
        TempTextFile file;
        std::string previousDirectory;
    };

    TEST_CLASS(CombatTests)
    {
    public:
        TEST_METHOD(OpenCombatSystemBuildsOneAttackEntryPerAttackSection)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            Assert::AreEqual(4, iAttackCount);

            AttackEntry *pvEntry = recCombatTables1A4E31.pvAttack;

            Assert::AreEqual(0, pvEntry->iType);
            Assert::AreEqual(1, pvEntry->iAttackCount);
            Assert::AreEqual(12001, pvEntry->iMinRange);
            Assert::AreEqual(20000, pvEntry->iMaxRange);
            Assert::AreEqual(10, pvEntry->iTotalDamage);

            AttackData *pvAttackData = pvEntry->rgpAttackData[0];

            Assert::IsNotNull(pvAttackData);
            Assert::AreEqual(1, pvAttackData->bInUse);
            Assert::AreEqual(12001, pvAttackData->iMinRange);
            Assert::AreEqual(20000, pvAttackData->iMaxRange);
            Assert::AreEqual(0, pvAttackData->iFirstCollideFrame);
            Assert::AreEqual(2, pvAttackData->iCollideDuration);
            Assert::AreEqual(3, pvAttackData->iFirstDefendFrame);
            Assert::AreEqual(7, pvAttackData->iDefendDuration);
            Assert::AreEqual(10, pvAttackData->iDamage);
            Assert::AreEqual(5, pvAttackData->iForce);
            Assert::AreEqual(0, pvAttackData->iType);
            Assert::AreEqual(1, pvAttackData->iDefense);
            Assert::AreEqual(64, pvAttackData->iArc);
            Assert::AreEqual(0, pvAttackData->iArcCenter);
            Assert::AreEqual(0, pvAttackData->iColVertex);
            Assert::AreEqual(0, pvAttackData->iColSphereSize);
            Assert::AreEqual(0, static_cast<int>(pvAttackData->bElevation));

            Assert::AreEqual(5 + ATTACK_ANIMATION_BASE, pvAttackData->iAnimation);

            pvEntry = &recCombatTables1A4E31.pvAttack[3];

            Assert::AreEqual(0, pvEntry->iType);
            Assert::AreEqual(1, pvEntry->iAttackCount);
            Assert::AreEqual(50, pvEntry->iMinRange);
            Assert::AreEqual(40000, pvEntry->iMaxRange);
            Assert::AreEqual(7, pvEntry->iTotalDamage);
        }

        TEST_METHOD(OpenCombatSystemCollectsThePartsOfAComboAttack)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            AttackEntry *pvEntry = &recCombatTables1A4E31.pvAttack[1];

            Assert::AreEqual(2, pvEntry->iType);
            Assert::AreEqual(2, pvEntry->iAttackCount);
            Assert::AreEqual(50, pvEntry->iMinRange);
            Assert::AreEqual(40000, pvEntry->iMaxRange);
            Assert::AreEqual(17, pvEntry->iTotalDamage);

            AttackData *pvFirstPart = pvEntry->rgpAttackData[0];
            AttackData *pvSecondPart = pvEntry->rgpAttackData[1];

            Assert::IsNotNull(pvFirstPart);
            Assert::IsNotNull(pvSecondPart);

            Assert::AreEqual(32, pvFirstPart->iArc);
            Assert::AreEqual(100, pvFirstPart->iMinRange);
            Assert::AreEqual(35000, pvFirstPart->iMaxRange);
            Assert::AreEqual(10, pvFirstPart->iDamage);
            Assert::AreEqual(3 + ATTACK_ANIMATION_BASE, pvFirstPart->iAnimation);
            Assert::AreEqual(2, static_cast<int>(pvFirstPart->bElevation));

            Assert::AreEqual(16, pvSecondPart->iArc);
            Assert::AreEqual(50, pvSecondPart->iMinRange);
            Assert::AreEqual(40000, pvSecondPart->iMaxRange);
            Assert::AreEqual(7, pvSecondPart->iDamage);
            Assert::AreEqual(4 + ATTACK_ANIMATION_BASE, pvSecondPart->iAnimation);
            Assert::AreEqual(0, static_cast<int>(pvSecondPart->bElevation));

            AttackData *pvThirdPart = pvEntry->rgpAttackData[2];

            Assert::IsNotNull(pvThirdPart);
            Assert::AreEqual(0, pvThirdPart->bInUse);
            Assert::AreEqual(0, pvThirdPart->iDamage);
        }

        TEST_METHOD(OpenCombatSystemGivesEachAttackTheCollisionTestItsSphereSizeNames)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            AttackData *pvPlainData = recCombatTables1A4E31.pvAttack[0].rgpAttackData[0];
            AttackData *pvSizedData = recCombatTables1A4E31.pvAttack[2].rgpAttackData[0];

            Assert::IsTrue(pvPlainData->pvCollisionTest == &CombatVertexCollisionTest);
            Assert::IsTrue(pvSizedData->pvCollisionTest == &CombatSphereCollisionTest);
        }

        TEST_METHOD(OpenCombatSystemBuildsTheDefendTable)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            Assert::AreEqual(2, iDefendCount);

            DefendEntry *pvEntry = recCombatTables1A4E31.pvDefend;

            Assert::AreEqual(0, pvEntry->iMinRange);
            Assert::AreEqual(45000, pvEntry->iMaxRange);
            Assert::AreEqual(0, pvEntry->iFirstCollideFrame);
            Assert::AreEqual(5, pvEntry->iCollideDuration);
            Assert::AreEqual(128, pvEntry->iArc);
            Assert::AreEqual(1 + ATTACK_ANIMATION_BASE, pvEntry->iAnimation);

            pvEntry = &recCombatTables1A4E31.pvDefend[1];

            Assert::AreEqual(10, pvEntry->iMinRange);
            Assert::AreEqual(30000, pvEntry->iMaxRange);
            Assert::AreEqual(2, pvEntry->iFirstCollideFrame);
            Assert::AreEqual(4, pvEntry->iCollideDuration);
            Assert::AreEqual(256, pvEntry->iArc);
            Assert::AreEqual(2 + ATTACK_ANIMATION_BASE, pvEntry->iAnimation);
        }

        TEST_METHOD(OpenCombatSystemBuildsTheTauntTableWithItsHolesAndTerminator)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            Assert::AreEqual(4, iTauntCount);

            TauntEntry *pvEntry = recCombatTables1A4E31.pvTaunt;

            Assert::AreEqual(10, static_cast<int>(pvEntry->bType));
            Assert::AreEqual(0, pvEntry->iAnimation);
            Assert::IsTrue(memcmp(&pvEntry->iRtxLabel, "&004", TAUNT_RTX_LABEL_SIZE) == 0);

            pvEntry = &recCombatTables1A4E31.pvTaunt[1];

            Assert::AreEqual(0, static_cast<int>(pvEntry->bType));
            Assert::AreEqual(0, pvEntry->iAnimation);
            Assert::AreEqual(0, pvEntry->iRtxLabel);

            pvEntry = &recCombatTables1A4E31.pvTaunt[2];

            Assert::AreEqual(11, static_cast<int>(pvEntry->bType));
            Assert::AreEqual(3 + TAUNT_ANIMATION_BASE, pvEntry->iAnimation);
            Assert::IsTrue(memcmp(&pvEntry->iRtxLabel, "&012", TAUNT_RTX_LABEL_SIZE) == 0);

            pvEntry = &recCombatTables1A4E31.pvTaunt[3];

            Assert::AreEqual(0, static_cast<int>(pvEntry->bType));
            Assert::AreEqual(0, pvEntry->iAnimation);
            Assert::AreEqual(0, pvEntry->iRtxLabel);

            pvEntry = &recCombatTables1A4E31.pvTaunt[iTauntCount];

            Assert::AreEqual(0, static_cast<int>(pvEntry->bType));
            Assert::AreEqual(0, pvEntry->iAnimation);
            Assert::AreEqual(0, pvEntry->iRtxLabel);
        }

        TEST_METHOD(OpenCombatSystemReadsTheCombatSettings)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            CombatFixture combat(strCombatIniForTests);

            Assert::AreEqual(57, recCombatSwordClanks1F057C.iSwordClank1);
            Assert::AreEqual(58, recCombatSwordClanks1F057C.iSwordClank2);
            Assert::AreEqual(500, iNonEngagedSpacing);

            Assert::AreEqual(200 << 8, iInCombatThreshold);
        }

        TEST_METHOD(DeinitializeCombatSystemFreesTheCombatTables)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            {
                CombatFixture combat(strCombatIniForTests);

                Assert::IsNotNull(recCombatTables1A4E31.pvAttack);
                Assert::IsNotNull(recCombatTables1A4E31.pvDefend);
                Assert::IsNotNull(recCombatTables1A4E31.pvTaunt);
            }

            Assert::IsNull(recCombatTables1A4E31.pvAttack);
            Assert::IsNull(recCombatTables1A4E31.pvDefend);
            Assert::IsNull(recCombatTables1A4E31.pvTaunt);

            CombatFixture reopened(strCombatIniForTests);

            Assert::IsNotNull(recCombatTables1A4E31.pvAttack);
            Assert::AreEqual(4, iAttackCount);
        }
    };

    class PaletteTableScope
    {
    public:
        PaletteTableScope()
            : rgbSaved(PALETTE_TABLE_SIZE + PALETTE_CLEAR_SLACK)
        {
            memcpy(rgbSaved.data(), rgPaletteBlocks226BE4, rgbSaved.size());
            memset(rgPaletteBlocks226BE4, 0, rgbSaved.size());
        }

        ~PaletteTableScope()
        {
            memcpy(rgPaletteBlocks226BE4, rgbSaved.data(), rgbSaved.size());
        }

    private:
        std::vector<unsigned char> rgbSaved;
    };

    class TextureSizeScope
    {
    public:
        TextureSizeScope(int iScaleY, int iScaleX, int dwFlags)
        {
            iSavedScaleY = rec3dfxTextScale24A9EC.recScale.iY;
            iSavedScaleX = rec3dfxTextScale24A9EC.recScale.iX;
            dwSavedFlags = dwTextureFlags3311A8;
            rec3dfxTextScale24A9EC.recScale.iY = iScaleY;
            rec3dfxTextScale24A9EC.recScale.iX = iScaleX;
            dwTextureFlags3311A8 = dwFlags;
        }

        ~TextureSizeScope()
        {
            rec3dfxTextScale24A9EC.recScale.iY = iSavedScaleY;
            rec3dfxTextScale24A9EC.recScale.iX = iSavedScaleX;
            dwTextureFlags3311A8 = dwSavedFlags;
        }

    private:
        int iSavedScaleY;
        int iSavedScaleX;
        int dwSavedFlags;
    };

    static void WriteTextureColumnOffset(unsigned char *rgbData, int iEntry, unsigned int ptrOffset)
    {
        rgbData[4 * iEntry] = static_cast<unsigned char>(ptrOffset & 0xFF);
        rgbData[4 * iEntry + 1] = static_cast<unsigned char>((ptrOffset >> 8) & 0xFF);
        rgbData[4 * iEntry + 2] = static_cast<unsigned char>((ptrOffset >> 16) & 0xFF);
        rgbData[4 * iEntry + 3] = static_cast<unsigned char>((ptrOffset >> 24) & 0xFF);
    }

    static void AreTextureScratchEqual(const unsigned char *rgbExpected, const unsigned char *rgbActual, int iCount)
    {
        for (int iIndex = 0; iIndex < iCount; ++iIndex)
        {
            Assert::AreEqual(static_cast<int>(rgbExpected[iIndex]), static_cast<int>(rgbActual[iIndex]));
        }
    }

    class FontSystemState
    {
    public:
        void Save()
        {
            iBoardOpen = b3dfxOpen1A6EBA;
            iVbeOpen = bVbeOpen1A3320;
            pvDrawTarget = pv3dfxDrawTarget1A6E86;
            iTextState = i3dfxTextState1A6E7D;
            iVideoMode = iVideoMode1A3300;
            iScreenWidth = recScreenGeometry2006DC.iWidth;
            iScreenHeight = recScreenGeometry2006DC.iHeight;
            fltScaleX = recScreenScale1A6E65.fltX;
            fltScaleY = recScreenScale1A6E65.fltY;
            iFlatTexture = i3dfxFlatTexture200718;
            iTableIndex = i3dfxTableIndex20072C;
            iSwapInterval = iBufferSwapInterval1A7DD8;
            iTextScaleX = rec3dfxTextScale24A9EC.recScale.iX;
            iTextScaleY = rec3dfxTextScale24A9EC.recScale.iY;
            iPalette = i3dfxPalette24AA68;
            iOriginX = i3dfxOriginX24AA40;
            iOriginY = i3dfxOriginY24AA44;
            fltWidth = flt3dfxWidth24AA4C;
            fltHeight = flt3dfxHeight24AA50;
            fltAspect = flt3dfxAspect24AA54;
            fltInvScale = flt3dfxInvScale24AA58;
            fltWindowAspect = flt3dfxAspect2C21F0;
            fltCenterX = flt3dfxCenterX2C21F8;
            fltCenterY = flt3dfxCenterY2C21FC;
            fltHeightOverWidth = flt3dfxHeightOverWidth2C2200;
            fltHalfWidth = flt3dfxHalfWidth2CA258;
            fltHalfHeight = flt3dfxHalfHeight2CA25C;
            iResolution = i3dfxResolution1A7DDC;
            iWidth = rec3dfxBoardSize1A7DE8.iWidth;
            iHeight = rec3dfxBoardSize1A7DE8.iHeight;
            iTextureListValid = iTextureListValid1A8144;
            iTextureStateLow = iTextureState1A813C;
            iTextureStateHigh = bTextureWarningState1A8140;
            strcpy_s(strPath, sizeof(strPath), str3dfxPath1A7E04);
            strcpy_s(strTexturePath, sizeof(strTexturePath), str3dfxTexturePath1A814C);
            strcpy_s(strArtPath, sizeof(strArtPath), strPathFXART);
            rgbPaletteBlocks.resize(2 * PALETTE_BLOCK_SIZE);
            memcpy(rgbPaletteBlocks.data(), rgPaletteBlocks226BE4 + 1, PALETTE_BLOCK_SIZE);
            memcpy(rgbPaletteBlocks.data() + PALETTE_BLOCK_SIZE, rgPaletteBlocks226BE4 + 3, PALETTE_BLOCK_SIZE);
        }

        void Restore() const
        {
            b3dfxOpen1A6EBA = static_cast<unsigned char>(iBoardOpen);
            bVbeOpen1A3320 = iVbeOpen;
            pv3dfxDrawTarget1A6E86 = pvDrawTarget;
            i3dfxTextState1A6E7D = iTextState;
            iVideoMode1A3300 = iVideoMode;
            recScreenGeometry2006DC.iWidth = iScreenWidth;
            recScreenGeometry2006DC.iHeight = iScreenHeight;
            recScreenScale1A6E65.fltX = fltScaleX;
            recScreenScale1A6E65.fltY = fltScaleY;
            i3dfxFlatTexture200718 = iFlatTexture;
            i3dfxTableIndex20072C = iTableIndex;
            iBufferSwapInterval1A7DD8 = iSwapInterval;
            rec3dfxTextScale24A9EC.recScale.iX = iTextScaleX;
            rec3dfxTextScale24A9EC.recScale.iY = iTextScaleY;
            i3dfxPalette24AA68 = iPalette;
            i3dfxOriginX24AA40 = iOriginX;
            i3dfxOriginY24AA44 = iOriginY;
            flt3dfxWidth24AA4C = fltWidth;
            flt3dfxHeight24AA50 = fltHeight;
            flt3dfxAspect24AA54 = fltAspect;
            flt3dfxInvScale24AA58 = fltInvScale;
            flt3dfxAspect2C21F0 = fltWindowAspect;
            flt3dfxCenterX2C21F8 = fltCenterX;
            flt3dfxCenterY2C21FC = fltCenterY;
            flt3dfxHeightOverWidth2C2200 = fltHeightOverWidth;
            flt3dfxHalfWidth2CA258 = fltHalfWidth;
            flt3dfxHalfHeight2CA25C = fltHalfHeight;
            i3dfxResolution1A7DDC = iResolution;
            rec3dfxBoardSize1A7DE8.iWidth = iWidth;
            rec3dfxBoardSize1A7DE8.iHeight = iHeight;
            iTextureListValid1A8144 = iTextureListValid;
            iTextureState1A813C = iTextureStateLow;
            bTextureWarningState1A8140 = iTextureStateHigh;
            strcpy_s(str3dfxPath1A7E04, sizeof(str3dfxPath1A7E04), strPath);
            strcpy_s(str3dfxTexturePath1A814C, sizeof(str3dfxTexturePath1A814C), strTexturePath);
            strcpy_s(strPathFXART, ART_PATH_SIZE, strArtPath);
            memcpy(rgPaletteBlocks226BE4 + 1, rgbPaletteBlocks.data(), PALETTE_BLOCK_SIZE);
            memcpy(rgPaletteBlocks226BE4 + 3, rgbPaletteBlocks.data() + PALETTE_BLOCK_SIZE, PALETTE_BLOCK_SIZE);
        }

    private:
        int iBoardOpen = 0;
        int iVbeOpen = 0;
        char *pvDrawTarget = NULL;
        int iTextState = 0;
        int iVideoMode = 0;
        int iScreenWidth = 0;
        int iScreenHeight = 0;
        float fltScaleX = 0.0f;
        float fltScaleY = 0.0f;
        int iFlatTexture = 0;
        int iTableIndex = 0;
        int iSwapInterval = 0;
        int iTextScaleX = 0;
        int iTextScaleY = 0;
        int iPalette = 0;
        int iOriginX = 0;
        int iOriginY = 0;
        float fltWidth = 0.0f;
        float fltHeight = 0.0f;
        float fltAspect = 0.0f;
        float fltInvScale = 0.0f;
        float fltWindowAspect = 0.0f;
        float fltCenterX = 0.0f;
        float fltCenterY = 0.0f;
        float fltHeightOverWidth = 0.0f;
        float fltHalfWidth = 0.0f;
        float fltHalfHeight = 0.0f;
        int iResolution = 0;
        int iWidth = 0;
        int iHeight = 0;
        int iTextureListValid = 0;
        int iTextureStateLow = 0;
        int iTextureStateHigh = 0;
        char strPath[THREEDFX_PATH_SIZE] = { 0 };
        char strTexturePath[THREEDFX_PATH_SIZE] = { 0 };
        char strArtPath[ART_PATH_SIZE] = { 0 };
        std::vector<unsigned char> rgbPaletteBlocks;
    };

    TEST_CLASS(ThreeDfxTests)
    {
    public:
        TEST_METHOD(Set3dfxPathAppendsTheBackslashThePathIsMissing)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Set3dfxPath(Mutable("C:\\Games\\Redguard"));
            Assert::AreEqual("C:\\Games\\Redguard\\", str3dfxPath1A7E04);

            Set3dfxPath(Mutable("C:\\Games\\Redguard\\"));
            Assert::AreEqual("C:\\Games\\Redguard\\", str3dfxPath1A7E04);

            Set3dfxPath(Mutable(""));
            Assert::AreEqual("\\", str3dfxPath1A7E04);
        }

        TEST_METHOD(SetTexturePathAppendsTheBackslashThePathIsMissing)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetTexturePath(Mutable("D:\\Textures"));
            Assert::AreEqual("D:\\Textures\\", str3dfxTexturePath1A814C);

            SetTexturePath(Mutable("D:\\Textures\\"));
            Assert::AreEqual("D:\\Textures\\", str3dfxTexturePath1A814C);

            SetTexturePath(Mutable(""));
            Assert::AreEqual("\\", str3dfxTexturePath1A814C);
        }

        TEST_METHOD(SetBufferSwapIntervalKeepsTheIntervalItIsGiven)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetBufferSwapInterval(3);
            Assert::AreEqual(3, iBufferSwapInterval1A7DD8);

            SetBufferSwapInterval(0);
            Assert::AreEqual(0, iBufferSwapInterval1A7DD8);
        }

        TEST_METHOD(SetTextScaleKeepsThePairItIsGivenInItsOwnOrder)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetTextScale(4, 2);
            Assert::AreEqual(4, rec3dfxTextScale24A9EC.recScale.iX);
            Assert::AreEqual(2, rec3dfxTextScale24A9EC.recScale.iY);
        }

        TEST_METHOD(SetScreenGeometryMeasuresTheWindowFromItsOrigin)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetScreenGeometry(10, 20, 650.0f, 500.0f, 0.788f);

            Assert::AreEqual(10, i3dfxOriginX24AA40);
            Assert::AreEqual(20, i3dfxOriginY24AA44);
            Assert::AreEqual(640.0f, flt3dfxWidth24AA4C, 1e-4f);
            Assert::AreEqual(480.0f, flt3dfxHeight24AA50, 1e-4f);
            Assert::AreEqual(320.0f, flt3dfxHalfWidth2CA258, 1e-4f);
            Assert::AreEqual(240.0f, flt3dfxHalfHeight2CA25C, 1e-4f);
            Assert::AreEqual(330.0f, flt3dfxCenterX2C21F8, 1e-4f);
            Assert::AreEqual(260.0f, flt3dfxCenterY2C21FC, 1e-4f);
            Assert::AreEqual(640.0f / 480.0f, flt3dfxAspect2C21F0, 1e-4f);
            Assert::AreEqual(480.0f / 640.0f, flt3dfxHeightOverWidth2C2200, 1e-4f);
            Assert::AreEqual(1.0f / 0.788f, flt3dfxInvScale24AA58, 1e-5f);
            Assert::AreEqual((640.0f / 480.0f) / 0.788f, flt3dfxAspect24AA54, 1e-4f);
        }

        TEST_METHOD(LoadColorTableReadsOneColorTableIntoItsPaletteBlock)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            std::vector<unsigned char> sample = MakeColorTableSample();
            TempBinaryFile file("rg_col1.col", sample.data(), sample.size());
            ArtPathScope artPath;
            PaletteTableScope palette;

            Assert::AreEqual(-1, LoadColorTable(Mutable("rg_col1.col"), 0, 1));

            Assert::AreEqual(FirstTableColor(0), rgPaletteBlocks226BE4[1].rgDwords[1]);
            Assert::AreEqual(FirstTableColor(1), rgPaletteBlocks226BE4[1].rgDwords[2]);
            Assert::AreEqual(FirstTableColor(127), rgPaletteBlocks226BE4[1].rgDwords[128]);
            Assert::AreEqual(FirstTableColor(254), rgPaletteBlocks226BE4[1].rgDwords[255]);
            Assert::AreEqual(FirstTableColor(255), rgPaletteBlocks226BE4[1].rgDwords[256]);

            Assert::AreEqual(0, rgPaletteBlocks226BE4[1].rgDwords[0]);
            Assert::AreEqual(0, rgPaletteBlocks226BE4[0].rgDwords[1]);

            Assert::AreEqual(FirstTableColor(255), rgPaletteBlocks226BE4[2].rgDwords[0]);
        }

        TEST_METHOD(LoadColorTableReadsTheTableTheFileOffsetNames)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            std::vector<unsigned char> sample = MakeColorTableSample();
            TempBinaryFile file("rg_col2.col", sample.data(), sample.size());
            ArtPathScope artPath;
            PaletteTableScope palette;

            Assert::AreEqual(-1, LoadColorTable(Mutable("rg_col2.col"), COL_SAMPLE_TABLE_SIZE, 0));

            Assert::AreEqual(SecondTableColor(0), rgPaletteBlocks226BE4[0].rgDwords[1]);
            Assert::AreEqual(SecondTableColor(1), rgPaletteBlocks226BE4[0].rgDwords[2]);
            Assert::AreEqual(SecondTableColor(255), rgPaletteBlocks226BE4[0].rgDwords[256]);
        }

        TEST_METHOD(LoadColorTableReportsAColorTableItCouldNotOpen)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            ArtPathScope artPath;

            Assert::AreEqual(0, LoadColorTable(Mutable("rg_col3.col"), 0, 0));
        }

        TEST_METHOD(LoadPaletteStoresTheColorsIntoTheBlockColorSlots)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            unsigned char rgbColors[COL_SAMPLE_TABLE_SIZE];
            PaletteTableScope palette;

            for (int iColor = 0; iColor != PALETTE_COLOR_COUNT; iColor++)
            {
                rgbColors[3 * iColor] = static_cast<unsigned char>(iColor);
                rgbColors[3 * iColor + 1] = static_cast<unsigned char>(255 - iColor);
                rgbColors[3 * iColor + 2] = static_cast<unsigned char>(7 * iColor);
            }

            Assert::AreEqual(FirstTableColor(255), LoadPalette(rgbColors, 3));

            Assert::AreEqual(FirstTableColor(0), rgPaletteBlocks226BE4[3].rgDwords[1]);
            Assert::AreEqual(FirstTableColor(1), rgPaletteBlocks226BE4[3].rgDwords[2]);
            Assert::AreEqual(FirstTableColor(200), rgPaletteBlocks226BE4[3].rgDwords[201]);
            Assert::AreEqual(FirstTableColor(255), rgPaletteBlocks226BE4[3].rgDwords[256]);

            Assert::AreEqual(0, rgPaletteBlocks226BE4[3].rgDwords[0]);

            Assert::AreEqual(FirstTableColor(255), rgPaletteBlocks226BE4[4].rgDwords[0]);
            Assert::AreEqual(0, rgPaletteBlocks226BE4[4].rgDwords[1]);
        }

        TEST_METHOD(SetPaletteRemembersTheBlockItHandsToTheBoard)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetPalette(5);
            Assert::AreEqual(5, i3dfxPalette24AA68);

            SetPalette(0);
            Assert::AreEqual(0, i3dfxPalette24AA68);
        }

        TEST_METHOD(FindClosestPaletteColorSkipsTheColorWhoseChannelBytesSumToTheGrayMarkerInTheEightBitWrap)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            unsigned char rgbPalette[3 * 3];

            rgbPalette[0] = 0;
            rgbPalette[1] = 0;
            rgbPalette[2] = 0;

            rgbPalette[3] = 150;
            rgbPalette[4] = 150;
            rgbPalette[5] = 145;

            rgbPalette[6] = 200;
            rgbPalette[7] = 200;
            rgbPalette[8] = 200;

            recPaletteSearch170979.iColorCount = 3;

            Assert::AreEqual(2, FindClosestPaletteColor(0, 0, 0, rgbPalette));
        }

        TEST_METHOD(FindClosestPaletteColorReportsTheBlueChannelOfTheColorItFindsUnchanged)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            unsigned char rgbPalette[3 * 3];

            rgbPalette[0] = 1;
            rgbPalette[1] = 2;
            rgbPalette[2] = 3;
            rgbPalette[3] = 10;
            rgbPalette[4] = 20;
            rgbPalette[5] = 30;
            rgbPalette[6] = 40;
            rgbPalette[7] = 50;
            rgbPalette[8] = 60;

            recPaletteSearch170979.iColorCount = 3;

            Assert::AreEqual(30, FindClosestPaletteColor(30, 20, 10, rgbPalette));
            Assert::AreEqual(30, recPaletteSearch170979.iResult);
        }
    };

    class FontSystemFixture
    {
    public:
        FontSystemFixture()
            : colorTableSample(MakeColorTableSample()),
              iniFile("SYSTEM.INI", "[3dfx]\r\nresolution = 7\r\n"),
              artDirectory("FXART"),
              colorTableFile("FXART\\REDGUARD.COL", colorTableSample.data(), colorTableSample.size())
        {
            char strDirectory[MAX_PATH];

            GetCurrentDirectoryA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            previousDirectory = strDirectory;

            GetTempPathA(MAX_PATH, strDirectory);
            strDirectory[MAX_PATH - 1] = '\0';
            SetCurrentDirectoryA(strDirectory);
            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, strDirectory);

            ParseCloseFile();
            state.Save();

            strcpy_s(strPathFXART, ART_PATH_SIZE, "FXART\\");

            iResult = OpenFontSystem();
        }

        ~FontSystemFixture()
        {
            state.Restore();
            ParseCloseFile();
            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, "");
            SetCurrentDirectoryA(previousDirectory.c_str());
        }

        int Result() const
        {
            return iResult;
        }

    private:
        std::vector<unsigned char> colorTableSample;
        TempTextFile iniFile;
        TempDirectory artDirectory;
        TempBinaryFile colorTableFile;
        std::string previousDirectory;
        FontSystemState state;
        int iResult = 0;
    };

    TEST_CLASS(FontSystemTests)
    {
    public:
        TEST_METHOD(OpenFontSystemReportsTheBoardAndTheScreenItOpenedFor)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FontSystemFixture font;

            Assert::AreEqual(1, font.Result());
            Assert::AreEqual(255, static_cast<int>(b3dfxOpen1A6EBA));
            Assert::AreEqual(480, recScreenGeometry2006DC.iWidth);
            Assert::AreEqual(640, recScreenGeometry2006DC.iHeight);
            Assert::AreEqual(1.0f, recScreenScale1A6E65.fltX, 1e-5f);
            Assert::AreEqual(1.0f, recScreenScale1A6E65.fltY, 1e-5f);
            Assert::AreEqual(12, iVideoMode1A3300);
            Assert::AreEqual(1, bVbeOpen1A3320);
            Assert::IsNull(pv3dfxDrawTarget1A6E86);
        }

        TEST_METHOD(OpenFontSystemSetsUpTheDrawingStateItDrawsWith)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FontSystemFixture font;

            Assert::AreEqual(1, iBufferSwapInterval1A7DD8);
            Assert::AreEqual(rec3dfxTextScalePair2006F8.iTextScaleA,
                         rec3dfxTextScale24A9EC.recScale.iX);
            Assert::AreEqual(rec3dfxTextScalePair2006F8.iTextScaleB,
                         rec3dfxTextScale24A9EC.recScale.iY);
            Assert::AreEqual(".\\", str3dfxPath1A7E04);
            Assert::AreEqual(".\\", str3dfxTexturePath1A814C);
            Assert::AreEqual(640.0f, flt3dfxWidth24AA4C, 1e-4f);
            Assert::AreEqual(480.0f, flt3dfxHeight24AA50, 1e-4f);
            Assert::AreEqual(1.0f / THREEDFX_GEOMETRY_SCALE, flt3dfxInvScale24AA58, 1e-5f);
            Assert::AreEqual(0, i3dfxTextState1A6E7D);
            Assert::AreEqual(1, iTextureListValid1A8144);
            Assert::AreEqual(0, bTextureWarningState1A8140);
            Assert::AreEqual(1, iTextureState1A813C);
        }

        TEST_METHOD(OpenFontSystemLoadsThePalettesItDrawsTheTextWith)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FontSystemFixture font;

            Assert::AreEqual(FirstTableColor(0), rgPaletteBlocks226BE4[1].rgDwords[1]);
            Assert::AreEqual(FirstTableColor(1), rgPaletteBlocks226BE4[1].rgDwords[2]);
            Assert::AreEqual(FirstTableColor(254), rgPaletteBlocks226BE4[1].rgDwords[255]);
            Assert::AreEqual(1, i3dfxPalette24AA68);

            Assert::AreEqual(0, rgPaletteBlocks226BE4[3].rgDwords[1]);
            Assert::AreEqual(0, rgPaletteBlocks226BE4[3].rgDwords[129]);
        }

        TEST_METHOD(OpenFontSystemRunsTheBoardOpenOnlyOnce)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FontSystemFixture font;

            SetBufferSwapInterval(7);
            SetPalette(9);
            SetScreenGeometry(4, 8, 104.0f, 108.0f, 1.0f);

            Assert::AreEqual(1, OpenFontSystem());

            Assert::AreEqual(7, iBufferSwapInterval1A7DD8);
            Assert::AreEqual(9, i3dfxPalette24AA68);
            Assert::AreEqual(100.0f, flt3dfxWidth24AA4C, 1e-4f);
            Assert::AreEqual(1.0f, flt3dfxInvScale24AA58, 1e-5f);
        }

        TEST_METHOD(OpenFontSystemTakesNoFlatTextureForTheFinalVersion)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            int iPrevious = iDebugFinalVersion;
            iDebugFinalVersion = 1;

            FontSystemFixture font;

            Assert::AreEqual(-1, i3dfxFlatTexture200718);

            iDebugFinalVersion = iPrevious;
        }

        TEST_METHOD(Init3dfxSurfaceStepsItsRowsByTheOpenedScreenWidth)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            int iPreviousBytesPerPixel = recScreenGeometry2006DC.iBytesPerPixel;
            int iPreviousRowBytes = recScreenGeometry2006DC.iRowBytes;
            int iPreviousTotalBytes = recScreenGeometry2006DC.iTotalBytes;
            int iPreviousWidthMinusOne = rec3dfxBoardSize1A7DE8.iWidthMinusOne;
            int iPreviousHeightMinusOne = rec3dfxBoardSize1A7DE8.iHeightMinusOne;

            FontSystemFixture font;

            Init3dfxSurface(0, 0);

            Assert::AreEqual(1, recScreenGeometry2006DC.iBytesPerPixel);
            Assert::AreEqual(640, recScreenGeometry2006DC.iRowBytes);
            Assert::AreEqual(640 * 480, recScreenGeometry2006DC.iTotalBytes);
            Assert::AreEqual(639, rec3dfxBoardSize1A7DE8.iWidthMinusOne);
            Assert::AreEqual(479, rec3dfxBoardSize1A7DE8.iHeightMinusOne);

            recScreenGeometry2006DC.iBytesPerPixel = iPreviousBytesPerPixel;
            recScreenGeometry2006DC.iRowBytes = iPreviousRowBytes;
            recScreenGeometry2006DC.iTotalBytes = iPreviousTotalBytes;
            rec3dfxBoardSize1A7DE8.iWidthMinusOne = iPreviousWidthMinusOne;
            rec3dfxBoardSize1A7DE8.iHeightMinusOne = iPreviousHeightMinusOne;
        }
    };

    class BoardOpenFixture
    {
    public:
        BoardOpenFixture()
        {
            GlideSst::SetHeadless(1);

            iGlideInitCount = GlideSst::Current().iGlideInitCount;
            iWindowOpenCount = GlideSst::Current().iWindowOpenCount;
            iLockCount = GlideSst::Current().iLockCount;
            iUnlockCount = GlideSst::Current().iUnlockCount;
            iSwapCount = GlideSst::Current().iSwapCount;
            iClearCount = GlideSst::Current().iClearCount;
            iFogTableCount = GlideSst::Current().iFogTableCount;

            strcpy_s(strPreviousArtPath, THREEDFX_PATH_SIZE, str3dfxArtPath1A800C);
            iPreviousTextScaleX = rec3dfxTextScale24A9EC.recScale.iX;
            iPreviousTextScaleY = rec3dfxTextScale24A9EC.recScale.iY;
            iPreviousResolution = i3dfxResolution1A7DDC;
            iPreviousWidth = rec3dfxBoardSize1A7DE8.iWidth;
            iPreviousHeight = rec3dfxBoardSize1A7DE8.iHeight;
        }

        ~BoardOpenFixture()
        {
            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, strPreviousArtPath);
            rec3dfxTextScale24A9EC.recScale.iX = iPreviousTextScaleX;
            rec3dfxTextScale24A9EC.recScale.iY = iPreviousTextScaleY;
            i3dfxResolution1A7DDC = iPreviousResolution;
            rec3dfxBoardSize1A7DE8.iWidth = iPreviousWidth;
            rec3dfxBoardSize1A7DE8.iHeight = iPreviousHeight;
        }

        int GlideInitCount() const { return GlideSst::Current().iGlideInitCount - iGlideInitCount; }
        int WindowOpenCount() const { return GlideSst::Current().iWindowOpenCount - iWindowOpenCount; }
        int LockCount() const { return GlideSst::Current().iLockCount - iLockCount; }
        int UnlockCount() const { return GlideSst::Current().iUnlockCount - iUnlockCount; }
        int SwapCount() const { return GlideSst::Current().iSwapCount - iSwapCount; }
        int ClearCount() const { return GlideSst::Current().iClearCount - iClearCount; }
        int FogTableCount() const { return GlideSst::Current().iFogTableCount - iFogTableCount; }

    private:
        SystemIniScope systemDirectory;

        int iGlideInitCount = 0;
        int iWindowOpenCount = 0;
        int iLockCount = 0;
        int iUnlockCount = 0;
        int iSwapCount = 0;
        int iClearCount = 0;
        int iFogTableCount = 0;

        char strPreviousArtPath[THREEDFX_PATH_SIZE];
        int iPreviousTextScaleX = 0;
        int iPreviousTextScaleY = 0;
        int iPreviousResolution = 0;
        int iPreviousWidth = 0;
        int iPreviousHeight = 0;
    };

    TEST_CLASS(BoardOpenTests)
    {
    public:
        TEST_METHOD(Open3DfxMapsEachResolutionToTheBoardItOpensFor)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            const int rgResolution[] = { 3, 7, 8, 9, 12, 13, 14 };
            const int rgWidth[] = { 512, 640, 800, 960, 1024, 1280, 1600 };
            const int rgHeight[] = { 384, 480, 600, 720, 768, 1024, 1280 };

            for (size_t i = 0; i < (sizeof(rgResolution) / sizeof(rgResolution[0])); i++)
            {
                Assert::AreEqual(-1, Open3Dfx(0, rgResolution[i]));
                Assert::AreEqual(rgResolution[i], i3dfxResolution1A7DDC);
                Assert::AreEqual(rgResolution[i], GlideSst::Current().iWindowResolution);
                Assert::AreEqual(rgWidth[i], rec3dfxBoardSize1A7DE8.iWidth);
                Assert::AreEqual(rgHeight[i], rec3dfxBoardSize1A7DE8.iHeight);
                Assert::AreEqual(rgWidth[i] - 1, rec3dfxBoardSize1A7DE8.iWidthMinusOne);
                Assert::AreEqual(rgHeight[i] - 1, rec3dfxBoardSize1A7DE8.iHeightMinusOne);
            }

            Assert::AreEqual(-1, Open3Dfx(0, 5));
            Assert::AreEqual(5, i3dfxResolution1A7DDC);
            Assert::AreEqual(1600, rec3dfxBoardSize1A7DE8.iWidth);
            Assert::AreEqual(1280, rec3dfxBoardSize1A7DE8.iHeight);
        }

        TEST_METHOD(Open3DfxOpensOneWindowForTheResolutionItIsGiven)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            Assert::AreEqual(-1, Open3Dfx(0, 8));

            Assert::AreEqual(1, board.GlideInitCount());
            Assert::AreEqual(1, board.WindowOpenCount());
            Assert::AreEqual(2, board.LockCount());
            Assert::AreEqual(2, board.UnlockCount());
            Assert::AreEqual(2, board.SwapCount());
            Assert::AreEqual(2, board.ClearCount());

            Assert::AreEqual(0, GlideSst::Current().iBoardSelected);
            Assert::AreEqual(8, GlideSst::Current().iWindowResolution);
            Assert::AreEqual(GR_REFRESH_60Hz, GlideSst::Current().iWindowRefresh);
            Assert::AreEqual(GR_COLORFORMAT_ARGB, GlideSst::Current().iWindowColorFormat);
            Assert::AreEqual(GR_ORIGIN_UPPER_LEFT, GlideSst::Current().iWindowOrigin);
            Assert::AreEqual(2, GlideSst::Current().iColorBuffers);
            Assert::AreEqual(1, GlideSst::Current().iAuxBuffers);

            Assert::AreEqual(GR_LFB_READ_ONLY, GlideSst::Current().iLastLockType);
            Assert::AreEqual(GR_BUFFER_BACKBUFFER, GlideSst::Current().iLastLockBuffer);
            Assert::AreEqual(GR_LFBWRITEMODE_565, GlideSst::Current().iLastLockWriteMode);
            Assert::AreEqual(GR_ORIGIN_UPPER_LEFT, GlideSst::Current().iLastLockOrigin);
            Assert::AreEqual(0, GlideSst::Current().bLastLockPixelPipeline);
            Assert::AreEqual(GR_LFB_READ_ONLY, GlideSst::Current().iLastUnlockType);
            Assert::AreEqual(GR_BUFFER_BACKBUFFER, GlideSst::Current().iLastUnlockBuffer);
        }

        TEST_METHOD(Open3DfxSetsTheDrawingStateTheGameDrawsWith)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            Assert::AreEqual(-1, Open3Dfx(0, 7));

            Assert::AreEqual(GR_BUFFER_BACKBUFFER, GlideSst::Current().iRenderBuffer);
            Assert::AreEqual(GR_DEPTHBUFFER_WBUFFER, GlideSst::Current().iDepthBufferMode);
            Assert::AreEqual(GR_CMP_LESS, GlideSst::Current().iDepthBufferFunction);
            Assert::AreEqual(1, GlideSst::Current().iDepthMask);
            Assert::AreEqual<FxI32>(GR_TEXTURECLAMP_WRAP, GlideSst::Current().tmuState[GR_TMU0].sClampMode);
            Assert::AreEqual<FxI32>(GR_TEXTURECLAMP_WRAP, GlideSst::Current().tmuState[GR_TMU0].tClampMode);
            Assert::AreEqual<FxI32>(GR_MIPMAP_DISABLE, GlideSst::Current().tmuState[GR_TMU0].mipMapMode);
            Assert::AreEqual(0, GlideSst::Current().tmuState[GR_TMU0].fLodBlend);
            Assert::AreEqual<FxI32>(GR_TEXTUREFILTER_BILINEAR, GlideSst::Current().tmuState[GR_TMU0].minFilterMode);
            Assert::AreEqual<FxI32>(GR_TEXTUREFILTER_BILINEAR, GlideSst::Current().tmuState[GR_TMU0].magFilterMode);
            Assert::AreEqual<FxI32>(GR_TEXTURECOMBINE_DECAL, GlideSst::Current().tmuState[GR_TMU0].combineFunction);
            Assert::AreEqual(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB, GlideSst::Current().iColorCombineFunction);
            Assert::AreEqual(GR_ALPHASOURCE_CC_ALPHA, GlideSst::Current().iAlphaSource);
            Assert::AreEqual(GR_DITHER_4x4, GlideSst::Current().iDitherMode);
            Assert::AreEqual(GR_FOG_DISABLE, GlideSst::Current().iFogMode);

            Assert::AreEqual(0, board.FogTableCount());
        }

        TEST_METHOD(Open3DfxClearsTheBoardStateItStartsFrom)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            strcpy_s(str3dfxArtPath1A800C, THREEDFX_PATH_SIZE, ".\\art\\");
            i3dfxSwapCounter2CA278 = 5;
            iTextureState1A813C = 3;
            i3dfxClearColor1A7DD4 = 12345;
            flt3dfxColor255CB4 = 1.0f;
            flt3dfxColor255CB8 = 2.0f;
            flt3dfxColor255CBC = 3.0f;
            rec3dfxColor22ABE8.recColor.fltRed = 5.0f;
            rec3dfxColor22ABE8.recColor.fltGreen = 6.0f;
            rec3dfxColor22ABE8.recColor.fltBlue = 7.0f;
            flt3dfxDrawValue24AA6C = 4.0f;
            rgPaletteBlocks226BE4[0].rgDwords[0] = 0x11223344;
            rgPaletteBlocks226BE4[0].rgDwords[1] = 0x55667788;
            rgPaletteBlocks226BE4[2].rgDwords[8] = 0x79AABBCC;
            rgPaletteBlocks226BE4[15].rgDwords[256] = 0x3DEEFF00;

            Assert::AreEqual(-1, Open3Dfx(0, 7));

            Assert::AreEqual(0, static_cast<int>(str3dfxArtPath1A800C[0]));
            Assert::AreEqual(0, i3dfxSwapCounter2CA278);
            Assert::AreEqual(0, iTextureState1A813C);
            Assert::AreEqual(0, i3dfxClearColor1A7DD4);
            Assert::AreEqual(1, rec3dfxTextScale24A9EC.recScale.iX);
            Assert::AreEqual(1, rec3dfxTextScale24A9EC.recScale.iY);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CB4, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CB8, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CBC, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxColor22ABE8.recColor.fltRed, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxColor22ABE8.recColor.fltGreen, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxColor22ABE8.recColor.fltBlue, 1e-5f);
            Assert::AreEqual(0.3826834f, flt3dfxDrawValue24AA6C, 1e-5f);

            Assert::AreEqual(0, rgPaletteBlocks226BE4[0].rgDwords[1]);
            Assert::AreEqual(0, rgPaletteBlocks226BE4[2].rgDwords[8]);
            Assert::AreEqual(0, rgPaletteBlocks226BE4[15].rgDwords[256]);

            Assert::AreEqual(0x11223344, rgPaletteBlocks226BE4[0].rgDwords[0]);

            Assert::AreEqual(2, board.SwapCount());
            Assert::AreEqual(2, board.ClearCount());
            Assert::AreEqual(0, static_cast<int>(GlideSst::Current().dwClearColor));
            Assert::AreEqual<GrAlpha_t>(0, GlideSst::Current().bClearAlpha);
            Assert::AreEqual<FxU16>(0xFFFF, GlideSst::Current().wClearDepth);
        }

        TEST_METHOD(Open3DfxBuildsTheRowTablesFromTheFrameBufferStride)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            Assert::AreEqual(-1, Open3Dfx(0, 7));

            constexpr int iStride = 640 * 2;

            Assert::AreEqual(0, rg3dfxRowWordTable248400[0]);
            Assert::AreEqual(iStride >> 1, rg3dfxRowWordTable248400[1]);
            Assert::AreEqual(599 * iStride >> 1, rg3dfxRowWordTable248400[599]);
            Assert::AreEqual(1199 * iStride >> 1, rg3dfxRowWordTable248400[THREEDFX_ROW_TABLE_SIZE - 1]);

            Assert::AreEqual(0, rg3dfxRowDwordTable2496C0[0]);
            Assert::AreEqual(iStride >> 2, rg3dfxRowDwordTable2496C0[1]);
            Assert::AreEqual(599 * iStride >> 2, rg3dfxRowDwordTable2496C0[599]);
            Assert::AreEqual(1199 * iStride >> 2, rg3dfxRowDwordTable2496C0[THREEDFX_ROW_TABLE_SIZE - 1]);
        }

        TEST_METHOD(Open3DfxOpensTheScreenGeometryOfTheWholeScreen)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            BoardOpenFixture board;

            Assert::AreEqual(-1, Open3Dfx(0, 9));

            Assert::AreEqual(0, i3dfxOriginX24AA40);
            Assert::AreEqual(0, i3dfxOriginY24AA44);
            Assert::AreEqual(960.0f, flt3dfxWidth24AA4C, 1e-4f);
            Assert::AreEqual(720.0f, flt3dfxHeight24AA50, 1e-4f);
            Assert::AreEqual(960.0f / 720.0f / THREEDFX_BOARD_GEOMETRY_SCALE, flt3dfxAspect24AA54, 1e-5f);
            Assert::AreEqual(1.0f / THREEDFX_BOARD_GEOMETRY_SCALE, flt3dfxInvScale24AA58, 1e-5f);
        }
    };

    TEST_CLASS(ThreeDfxTableTests)
    {
    public:
        static void ArePointersEqual(const void *pvExpected, const void *pvActual)
        {
            Assert::AreEqual((void *)pvExpected, (void *)pvActual);
        }
        TEST_METHOD(Generate3dfxMathTablesFillsTheAngleTables)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Generate3dfxMathTables();

            Assert::AreEqual(0x1F, dwFpuControlWord24AA70);

            Assert::AreEqual(0.0f, rgflt3dfxAngleTable2BF9E4[0], 1e-5f);
            Assert::AreEqual(1.0f, rgflt3dfxAngleTable2BF9E4[512], 1e-5f);
            Assert::AreEqual(1.0f, rgflt3dfxCosTable1A7E00[0], 1e-5f);
            Assert::AreEqual(0.0f, rgflt3dfxCosTable1A7E00[512], 1e-5f);

            Assert::AreEqual(1.0f, rgflt3dfxAngleTable2BF9E4[THREEDFX_SINE_SAMPLE_COUNT - 1], 1e-5f);

            Assert::AreEqual(-1.5707964f, rgflt3dfxAsinTable244000[0], 1e-5f);
            Assert::AreEqual(3.1415927f, rgflt3dfxAcosTable246400[0], 1e-5f);

            Assert::AreEqual(0.0f, rgflt3dfxAsinTable244000[1024], 1e-5f);
            Assert::AreEqual(1.5707964f, rgflt3dfxAcosTable246400[1024], 1e-5f);

            Assert::AreEqual(1.5265986f, rgflt3dfxAsinTable244000[THREEDFX_ASIN_SAMPLE_COUNT - 1], 1e-5f);
            Assert::AreEqual(0.0441978f, rgflt3dfxAcosTable246400[THREEDFX_ASIN_SAMPLE_COUNT - 1], 1e-5f);

            for (int iSample = 0; iSample < THREEDFX_ASIN_SAMPLE_COUNT; iSample++)
            {
                Assert::AreEqual(1.5707963f, rgflt3dfxAsinTable244000[iSample] + rgflt3dfxAcosTable246400[iSample], 1e-4f);
            }
        }

        TEST_METHOD(Generate3dfxMathTablesFillsTheSquareRootTables)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Generate3dfxMathTables();

            Assert::AreEqual(0, rgdw3dfxSqrtTable246000[0]);
            Assert::AreEqual(0, rgdw3dfxReciprocalSqrtTable243C00[0]);

            Assert::AreEqual(0x340000, rgdw3dfxSqrtTable246000[THREEDFX_SQRT_TABLE_COUNT - 1]);

            Assert::AreEqual(0x350000, rgdw3dfxSqrtTable246000[THREEDFX_SQRT_TABLE_COUNT]);
            Assert::AreEqual(0x350000, rgdw3dfxReciprocalSqrtTable243C00[THREEDFX_SQRT_TABLE_COUNT]);

            Assert::AreEqual(0x7F0000, rgdw3dfxSqrtTable246000[THREEDFX_SQRT_INDEX_COUNT - 1]);
            Assert::AreEqual(0x000000, rgdw3dfxReciprocalSqrtTable243C00[THREEDFX_SQRT_INDEX_COUNT - 1]);

            Assert::AreEqual(THREEDFX_SQRT_INDEX_COUNT - 1, (THREEDFX_SQRT_MANTISSA_MASK >> 16) + THREEDFX_SQRT_TABLE_COUNT);
        }

        TEST_METHOD(SetLightDirectionNormalizesTheDirectionItIsGiven)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetLightDirection(0.0f, 0.0f, 0.0f, 1.0f, 2.0f, 3.0f);

            Assert::AreEqual(0, iLightOn255C7C);

            SetLightDirection(3.0f, 0.0f, 4.0f, 11.0f, 22.0f, 33.0f);

            Assert::AreEqual(1, iLightOn255C7C);
            Assert::AreEqual(11.0f, rec3dfxLight255C8C.recColor.fltRed, 1e-5f);
            Assert::AreEqual(22.0f, rec3dfxLight255C8C.recColor.fltGreen, 1e-5f);
            Assert::AreEqual(33.0f, rec3dfxLight255C8C.recColor.fltBlue, 1e-5f);
            Assert::AreEqual(0.6f, rec3dfxLight255C8C.recDirection.fltX, 1e-5f);
            Assert::AreEqual(0.0f, rec3dfxLight255C8C.recDirection.fltY, 1e-5f);
            Assert::AreEqual(0.8f, rec3dfxLight255C8C.recDirection.fltZ, 1e-5f);

            SetLightDirection(0.0f, 0.0f, 0.0f, 4.0f, 5.0f, 6.0f);

            Assert::AreEqual(0, iLightOn255C7C);
        }

        TEST_METHOD(BuildScapeGridFillsEveryCellFromTheScapeTextureBlocks)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbFirstBlock[8192];
            static unsigned char rgbSecondBlock[8192];

            memset(rgbFirstBlock, 3, sizeof(rgbFirstBlock));
            memset(rgbSecondBlock, 7, sizeof(rgbSecondBlock));

            pv3dfxTextureBlock1A810C = rgbFirstBlock;
            pv3dfxTextureBlock2A8110 = rgbSecondBlock;
            dw3dfxTextureWidth1A8114 = 128;
            rgfltScapeHaze211068[3] = -5.0f;

            recCameraPositionCache1A8120.recCell.iZ = 17;
            recCameraPositionCache1A8120.recCell.iX = 17;

            BuildScapeGrid();

            Assert::AreEqual(0.0f, rgrecScapeCell211428[0].fPositionZ, 1e-5f);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[0].fPositionX, 1e-5f);
            Assert::AreEqual(-5.0f, rgrecScapeCell211428[0].fHaze, 1e-5f);
            Assert::AreEqual(7, rgrecScapeCell211428[0].iColorIndex);

            Assert::AreEqual(256.0f, rgrecScapeCell211428[THREEDFX_SCAPE_GRID_COUNT + 2].fPositionZ, 1e-5f);
            Assert::AreEqual(512.0f, rgrecScapeCell211428[THREEDFX_SCAPE_GRID_COUNT + 2].fPositionX, 1e-5f);

            Assert::AreEqual(8448.0f, rgrecScapeCell211428[THREEDFX_SCAPE_CELL_COUNT - 1].fPositionZ, 1e-5f);
            Assert::AreEqual(8448.0f, rgrecScapeCell211428[THREEDFX_SCAPE_CELL_COUNT - 1].fPositionX, 1e-5f);
        }

        TEST_METHOD(ReadWorldSurfaceByteAtPointPairsTheColumnWithThePointXAxis)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbSecondBlock[64];

            for (int iIndex = 0; iIndex < 64; iIndex++)
            {
                rgbSecondBlock[iIndex] = (unsigned char)iIndex;
            }

            pv3dfxTextureBlock2A8110 = rgbSecondBlock;
            dw3dfxTextureWidth1A8114 = 8;
            dw3dfxTextureHeight1A8118 = 8;

            Assert::AreEqual(42, ReadWorldSurfaceByteAtPoint(2.5f * THREEDFX_SCAPE_CELL_SIZE, 4.5f * THREEDFX_SCAPE_CELL_SIZE));

            Assert::AreEqual(28, ReadWorldSurfaceByteAtPoint(4.5f * THREEDFX_SCAPE_CELL_SIZE, 2.5f * THREEDFX_SCAPE_CELL_SIZE));
        }

        TEST_METHOD(ReadWorldSurfaceByteAtPointRoundsTheCellIndicesToTheNearestInt)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbSecondBlock[64];

            for (int iIndex = 0; iIndex < 64; iIndex++)
            {
                rgbSecondBlock[iIndex] = (unsigned char)iIndex;
            }

            pv3dfxTextureBlock2A8110 = rgbSecondBlock;
            dw3dfxTextureWidth1A8114 = 8;
            dw3dfxTextureHeight1A8118 = 8;

            Assert::AreEqual(34, ReadWorldSurfaceByteAtPoint(2.0f * THREEDFX_SCAPE_CELL_SIZE, 3.0f * THREEDFX_SCAPE_CELL_SIZE));
        }

        TEST_METHOD(ReadWorldSurfaceByteAtPointRejectsTheCellsOutsideTheGrid)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbSecondBlock[64];

            for (int iIndex = 0; iIndex < 64; iIndex++)
            {
                rgbSecondBlock[iIndex] = (unsigned char)iIndex;
            }

            pv3dfxTextureBlock2A8110 = rgbSecondBlock;
            dw3dfxTextureWidth1A8114 = 8;
            dw3dfxTextureHeight1A8118 = 8;

            Assert::AreEqual(8, ReadWorldSurfaceByteAtPoint(0.5f * THREEDFX_SCAPE_CELL_SIZE, 0.75f * THREEDFX_SCAPE_CELL_SIZE));

            Assert::AreEqual(62, ReadWorldSurfaceByteAtPoint(6.5f * THREEDFX_SCAPE_CELL_SIZE, 6.75f * THREEDFX_SCAPE_CELL_SIZE));

            Assert::AreEqual(-1, ReadWorldSurfaceByteAtPoint(7.5f * THREEDFX_SCAPE_CELL_SIZE, 4.5f * THREEDFX_SCAPE_CELL_SIZE));

            Assert::AreEqual(-1, ReadWorldSurfaceByteAtPoint(-0.5f * THREEDFX_SCAPE_CELL_SIZE, 4.5f * THREEDFX_SCAPE_CELL_SIZE));

            Assert::AreEqual(-1, ReadWorldSurfaceByteAtPoint(2.5f * THREEDFX_SCAPE_CELL_SIZE, 0.0f));

            Assert::AreEqual(-1, ReadWorldSurfaceByteAtPoint(8.0f * THREEDFX_SCAPE_CELL_SIZE, 4.5f * THREEDFX_SCAPE_CELL_SIZE));
            Assert::AreEqual(-1, ReadWorldSurfaceByteAtPoint(2.5f * THREEDFX_SCAPE_CELL_SIZE, 7.0f * THREEDFX_SCAPE_CELL_SIZE));
        }

        TEST_METHOD(UpdateScapeCellNormalsBuildsTheTwoNormalsOfEveryFlaggedCell)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Generate3dfxMathTables();

            for (int iCell = 0; iCell < THREEDFX_SCAPE_CELL_COUNT; iCell++)
            {
                int iRow = iCell / THREEDFX_SCAPE_GRID_COUNT;
                int iColumn = iCell % THREEDFX_SCAPE_GRID_COUNT;

                rgrecScapeCell211428[iCell].fPositionZ = (float)(iRow * 256);
                rgrecScapeCell211428[iCell].fPositionX = (float)(iColumn * 256);
                rgrecScapeCell211428[iCell].fHaze = 0.0f;
                rgrecScapeCell211428[iCell].fNormalZ = 1234.0f;
                rgrecScapeCell211428[iCell].fNormalHaze = 1234.0f;
                rgrecScapeCell211428[iCell].fNormalX = 1234.0f;
                rgrecScapeCell211428[iCell].fSecondNormalZ = 1234.0f;
                rgrecScapeCell211428[iCell].fSecondNormalHaze = 1234.0f;
                rgrecScapeCell211428[iCell].fSecondNormalX = 1234.0f;
            }

            memset(rgiScapeCellFlag20FE58, 0, sizeof(rgiScapeCellFlag20FE58));

            UpdateScapeCellNormals(FALSE);

            Assert::AreEqual(1234.0f, rgrecScapeCell211428[34 * 5 + 5].fNormalHaze, 1e-5f);

            rgiScapeCellFlag20FE58[34 * 5 + 5] = 1;

            UpdateScapeCellNormals(FALSE);

            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fNormalZ, 1e-5f);
            Assert::AreEqual(-1.0f, rgrecScapeCell211428[34 * 5 + 5].fNormalHaze, 1e-5f);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fNormalX, 1e-5f);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fSecondNormalZ, 1e-5f);
            Assert::AreEqual(-1.0f, rgrecScapeCell211428[34 * 5 + 5].fSecondNormalHaze, 1e-5f);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fSecondNormalX, 1e-5f);
            Assert::AreEqual(1234.0f, rgrecScapeCell211428[34 * 5 + 6].fNormalHaze, 1e-5f);

            UpdateScapeCellNormals(TRUE);

            Assert::AreEqual(-1.0f, rgrecScapeCell211428[34 * 5 + 6].fNormalHaze, 1e-5f);
            Assert::AreEqual(-1.0f, rgrecScapeCell211428[34 * 20 + 20].fNormalHaze, 1e-5f);
        }

        TEST_METHOD(UpdateScapeCellLightNormalsSumsTheSixNormalsOfTheSquareThatEndsAtTheCell)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Generate3dfxMathTables();

            for (int iCell = 0; iCell < THREEDFX_SCAPE_CELL_COUNT; iCell++)
            {
                rgrecScapeCell211428[iCell].fNormalX = 1.0f;
                rgrecScapeCell211428[iCell].fNormalHaze = 2.0f;
                rgrecScapeCell211428[iCell].fNormalZ = 3.0f;
                rgrecScapeCell211428[iCell].fSecondNormalX = 4.0f;
                rgrecScapeCell211428[iCell].fSecondNormalHaze = 5.0f;
                rgrecScapeCell211428[iCell].fSecondNormalZ = 6.0f;
                rgrecScapeCell211428[iCell].fLightZ = 1234.0f;
                rgrecScapeCell211428[iCell].fLightHaze = 1234.0f;
                rgrecScapeCell211428[iCell].fLightX = 1234.0f;
            }

            memset(rgiScapeCellFlag20FE58, 0, sizeof(rgiScapeCellFlag20FE58));

            UpdateScapeCellLightNormals(FALSE);

            Assert::AreEqual(1234.0f, rgrecScapeCell211428[34 * 5 + 5].fLightZ, 1e-5f);

            UpdateScapeCellLightNormals(TRUE);

            Assert::AreEqual(0.51953125f, rgrecScapeCell211428[34 * 5 + 5].fLightX, 1e-5f);
            Assert::AreEqual(0.57421875f, rgrecScapeCell211428[34 * 5 + 5].fLightHaze, 1e-5f);
            Assert::AreEqual(0.62890625f, rgrecScapeCell211428[34 * 5 + 5].fLightZ, 1e-5f);
        }

        TEST_METHOD(UpdateScapeCellLightNormalsOfAFlatGridPointsTheLightNormalAtTheSun)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Generate3dfxMathTables();

            for (int iCell = 0; iCell < THREEDFX_SCAPE_CELL_COUNT; iCell++)
            {
                rgrecScapeCell211428[iCell].fNormalX = 0.0f;
                rgrecScapeCell211428[iCell].fNormalHaze = -1.0f;
                rgrecScapeCell211428[iCell].fNormalZ = 0.0f;
                rgrecScapeCell211428[iCell].fSecondNormalX = 0.0f;
                rgrecScapeCell211428[iCell].fSecondNormalHaze = -1.0f;
                rgrecScapeCell211428[iCell].fSecondNormalZ = 0.0f;
                rgrecScapeCell211428[iCell].fLightZ = 1234.0f;
                rgrecScapeCell211428[iCell].fLightHaze = 1234.0f;
                rgrecScapeCell211428[iCell].fLightX = 1234.0f;
            }

            UpdateScapeCellLightNormals(TRUE);

            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fLightX, 1e-5f);
            Assert::AreEqual(-0.99609375f, rgrecScapeCell211428[34 * 5 + 5].fLightHaze, 1e-5f);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[34 * 5 + 5].fLightZ, 1e-5f);
        }

        TEST_METHOD(LightScapeCellColorAddsTheLightOfASurfaceFacingAwayFromTheLight)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static float rgfltColor[THREEDFX_COLOR_PART_COUNT];
            static float rgfltLightNormal[THREEDFX_COLOR_PART_COUNT];

            Set3dfxAmbientColor(10.0f, 20.0f, 30.0f);
            SetLightDirection(0.0f, 0.0f, -1.0f, 100.0f, 100.0f, 100.0f);

            rgfltLightNormal[0] = 0.0f;
            rgfltLightNormal[1] = 0.0f;
            rgfltLightNormal[2] = 1.0f;

            LightScapeCellColor(rgfltColor, rgfltLightNormal);

            Assert::AreEqual(110.0f, rgfltColor[0], 1e-5f);
            Assert::AreEqual(120.0f, rgfltColor[1], 1e-5f);
            Assert::AreEqual(130.0f, rgfltColor[2], 1e-5f);

            rgfltLightNormal[2] = -1.0f;

            LightScapeCellColor(rgfltColor, rgfltLightNormal);

            Assert::AreEqual(10.0f, rgfltColor[0], 1e-5f);
            Assert::AreEqual(20.0f, rgfltColor[1], 1e-5f);
            Assert::AreEqual(30.0f, rgfltColor[2], 1e-5f);

            Set3dfxAmbientColor(300.0f, -5.0f, 100.0f);
            SetLightDirection(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

            LightScapeCellColor(rgfltColor, rgfltLightNormal);

            Assert::AreEqual(THREEDFX_MAX_COLOR, rgfltColor[0], 1e-5f);
            Assert::AreEqual(0.0f, rgfltColor[1], 1e-5f);
            Assert::AreEqual(100.0f, rgfltColor[2], 1e-5f);
        }

        TEST_METHOD(UpdateCameraSystemsRunsTheCellUpdatesOnlyForANewCameraCell)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbFirstBlock[8192];
            static unsigned char rgbSecondBlock[8192];

            memset(rgbFirstBlock, 0, sizeof(rgbFirstBlock));
            memset(rgbSecondBlock, 0, sizeof(rgbSecondBlock));

            pv3dfxTextureBlock1A810C = rgbFirstBlock;
            pv3dfxTextureBlock2A8110 = rgbSecondBlock;
            dw3dfxTextureWidth1A8114 = 128;

            rec3dfxCameraPosition2CA268.recPosition.fltX = (float)(17.0 * THREEDFX_SCAPE_CELL_SIZE);
            rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)(17.0 * THREEDFX_SCAPE_CELL_SIZE);
            recCameraPositionCache1A8120.recCell.iZ = -1;
            recCameraPositionCache1A8120.recCell.iX = -1;

            UpdateCameraSystems();

            Assert::AreEqual(17, recCameraPositionCache1A8120.recCell.iZ);
            Assert::AreEqual(17, recCameraPositionCache1A8120.recCell.iX);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[0].fPositionZ, 1e-5f);

            rgrecScapeCell211428[0].fPositionZ = -1234.0f;

            UpdateCameraSystems();

            Assert::AreEqual(-1234.0f, rgrecScapeCell211428[0].fPositionZ, 1e-5f);

            rec3dfxCameraPosition2CA268.recPosition.fltX = (float)(18.0 * THREEDFX_SCAPE_CELL_SIZE);

            UpdateCameraSystems();

            Assert::AreEqual(18, recCameraPositionCache1A8120.recCell.iX);
            Assert::AreEqual(0.0f, rgrecScapeCell211428[0].fPositionZ, 1e-5f);
            Assert::AreEqual(256.0f, rgrecScapeCell211428[0].fPositionX, 1e-5f);
        }

        TEST_METHOD(Clear3dfxBlockClearsTheBlockAndTheValuesThatGoWithIt)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            rg3dfxDrawBlock22AC00[0].fltAnimationOffset = 7.0f;
            rg3dfxDrawBlock22AC00[THREEDFX_DRAW_BLOCK_RECORD_COUNT - 1].rgfltColumnTow[THREEDFX_DRAW_BLOCK_COLUMN_COUNT - 1] = 9.0f;
            flt3dfxColor255CC0 = 1.0f;
            flt3dfxColor255CC4 = 2.0f;
            flt3dfxColor255CC8 = 3.0f;
            flt3dfxValue255CCC = 4.0f;
            i3dfxDrawBlockRecordIndex255CD0 = 12345;
            b3dfxBlockFlag1A7CCC = 1;

            Clear3dfxBlockDC398();

            Assert::AreEqual(0.0f, rg3dfxDrawBlock22AC00[0].fltAnimationOffset, 1e-5f);
            Assert::AreEqual(0.0f, rg3dfxDrawBlock22AC00[THREEDFX_DRAW_BLOCK_RECORD_COUNT - 1].rgfltColumnTow[THREEDFX_DRAW_BLOCK_COLUMN_COUNT - 1], 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CC0, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CC4, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxColor255CC8, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, flt3dfxValue255CCC, 1e-5f);
            Assert::AreEqual(0, i3dfxDrawBlockRecordIndex255CD0);
            Assert::AreEqual(0, static_cast<int>(b3dfxBlockFlag1A7CCC));
        }

        TEST_METHOD(Build3dfxTablesPointsEveryEntryAtItsRecords)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Build3dfxTablesDB258();

            Assert::AreEqual(0, rec3dfxStateBlock2BF4D8.dwOffset00);
            Assert::AreEqual(0, rec3dfxStateBlock2BF4D8.dwOffset04);
            Assert::AreEqual(THREEDFX_TABLE_Z_VALUE, rec3dfxStateBlock2BF4D8.fltOffset08, 1e-5f);

            constexpr int iEntry = THREEDFX_TABLE_ENTRY_COUNT - 1;
            ThreedfxTableRecord27CCD8 *pvRecord = &rgrec3dfxTableRecord27CCD8[iEntry];

            ArePointersEqual(pvRecord, rg3dfxTableEntries255CD8[iEntry].pvSubBlock);
            Assert::AreEqual(4, pvRecord->iVertexCount);
            Assert::AreEqual(1, pvRecord->iTextureRecordCount);
            Assert::AreEqual(1, pvRecord->iBlockCount);
            Assert::AreEqual(4, pvRecord->iFrameRecordCount);
            ArePointersEqual(&rgrec3dfxTableRecord298CD8[iEntry], pvRecord->pvBlockList);
            ArePointersEqual(&rgrec3dfxTableTriplePointers2A8CD8[iEntry], pvRecord->pvUvSlotList);
            ArePointersEqual(&rgrec3dfxTableRecord29CCD8[iEntry], pvRecord->pvUvTripleList);
            ArePointersEqual(&rg3dfxTableVertices28CCD8[iEntry], pvRecord->pvVertexList);
            ArePointersEqual(&rec3dfxStateBlock2BF4D8, pvRecord->pvNormalList);
            ArePointersEqual(&rgrec3dfxTableRecord2ACCD8[iEntry], pvRecord->pvTextureRecordList);

            for (int iTriple = 0; iTriple < 4; iTriple++)
            {
                ArePointersEqual(&rgrec3dfxTableRecord29CCD8[iEntry].rgTriples[iTriple],
                    rgrec3dfxTableTriplePointers2A8CD8[iEntry].rgpTriples[iTriple]);
                Assert::AreEqual(0, rgrec3dfxTableRecord29CCD8[iEntry].rgTriples[iTriple].iOffset00);
                Assert::AreEqual(0, rgrec3dfxTableRecord29CCD8[iEntry].rgTriples[iTriple].iOffset04);
                Assert::AreEqual(THREEDFX_TABLE_Z_VALUE,
                    rgrec3dfxTableRecord29CCD8[iEntry].rgTriples[iTriple].fltOffset08, 1e-5f);
            }

            ArePointersEqual(&rg3dfxTableVertices28CCD8[iEntry],
                rgrec3dfxTableRecord298CD8[iEntry].pvVertices);
            ArePointersEqual(&rec3dfxStateBlock2BF4D8, rgrec3dfxTableRecord298CD8[iEntry].pvStateBlock);

            ThreedfxTableRecord2ACCD8 *pvDescriptor = &rgrec3dfxTableRecord2ACCD8[iEntry];
            ThreedfxTableUvPair2B74D8 *pvParts = rg3dfxTableUvPairs2B74D8[iEntry].rgPairs;

            Assert::AreEqual(4, static_cast<int>(pvDescriptor->recTextureRecord.bFrameCount));
            Assert::AreEqual(0, (int)pvDescriptor->rgFrameRecords[0].dwVertexIndex);
            Assert::AreEqual(1, (int)pvDescriptor->rgFrameRecords[1].dwVertexIndex);
            Assert::AreEqual(2, (int)pvDescriptor->rgFrameRecords[2].dwVertexIndex);
            Assert::AreEqual(3, (int)pvDescriptor->rgFrameRecords[3].dwVertexIndex);
            ArePointersEqual(pvParts, pvDescriptor->rgFrameRecords[0].pvUvPair);
            ArePointersEqual(pvParts + 1, pvDescriptor->rgFrameRecords[1].pvUvPair);
            ArePointersEqual(pvParts + 2, pvDescriptor->rgFrameRecords[2].pvUvPair);
            ArePointersEqual(pvParts + 3, pvDescriptor->rgFrameRecords[3].pvUvPair);
        }

        TEST_METHOD(TableRecordStandsOnTheSubBlockHeaderSlots)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            Build3dfxTablesDB258();

            constexpr int iEntry = THREEDFX_TABLE_ENTRY_COUNT - 1;
            ThreedfxTableRecord27CCD8 *pvRecord = &rgrec3dfxTableRecord27CCD8[iEntry];
            ResourceSubBlock *pvSubBlock = rg3dfxTableEntries255CD8[iEntry].pvSubBlock;

            Assert::AreEqual(sizeof(ThreedfxTableRecord27CCD8), sizeof(ResourceSubBlock));
            ArePointersEqual((ResourceSubBlock *)pvRecord, pvSubBlock);

            Assert::AreEqual(pvRecord->iVertexCount, pvSubBlock->iVertexCount);
            Assert::AreEqual(pvRecord->iTextureRecordCount, pvSubBlock->iTextureRecordCount);
            Assert::AreEqual(pvRecord->fRadius, pvSubBlock->fRadius, 1e-5f);
            Assert::AreEqual(pvRecord->iBlockCount, pvSubBlock->iBlockCount);
            Assert::AreEqual(pvRecord->iFrameRecordCount, pvSubBlock->iFrameRecordCount);

            ArePointersEqual(&rgrec3dfxTableRecord298CD8[iEntry], pvSubBlock->pvBlockList);
            ArePointersEqual(&rg3dfxTableVertices28CCD8[iEntry], pvSubBlock->pvBlockList->pvVertices);
            ArePointersEqual(&rec3dfxStateBlock2BF4D8, pvSubBlock->pvBlockList->pvNormals);
            ArePointersEqual(&rgrec3dfxTableTriplePointers2A8CD8[iEntry], pvSubBlock->pvUvSlotList);
            ArePointersEqual(&rgrec3dfxTableRecord29CCD8[iEntry].rgTriples[0], pvSubBlock->pvUvSlotList[0]);
            ArePointersEqual(&rgrec3dfxTableRecord29CCD8[iEntry], pvSubBlock->pvUvTripleList);
            ArePointersEqual(&rg3dfxTableVertices28CCD8[iEntry], pvSubBlock->pvVertexList);
            ArePointersEqual(&rec3dfxStateBlock2BF4D8, pvSubBlock->pvNormalList);
            ArePointersEqual(&rgrec3dfxTableRecord2ACCD8[iEntry], pvSubBlock->pvTextureRecordList);

            Assert::AreEqual(4, static_cast<int>(pvSubBlock->pvTextureRecordList->bFrameCount));
            Assert::AreEqual((int)rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[0].dwVertexIndex,
                (int)pvSubBlock->pvTextureRecordList->dwTextureRecord);

            ArePointersEqual(nullptr, pvSubBlock->pvCollisionRecords);
            ArePointersEqual(nullptr, pvSubBlock->pvUvPairList);
            Assert::AreEqual(0, pvSubBlock->iAllocatedSize);
            Assert::AreEqual(0, pvSubBlock->iCollisionRecordCount);
        }

        TEST_METHOD(ResetTextureSystemClearsTheSystemAndPicksTheUpload)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            strcpy_s(str3dfxTexturePath1A814C, FXTEX_PATH_SIZE, ".\\textures\\");
            rec3dfxTextureList2CA2C4.dwCount = 7;
            ((unsigned char *)&rec3dfxTextureList2CA2C4)[FXTEX_LIST_SIZE - 1] = 9;
            rgdw3dfxTextureCache24A980[0] = 11;
            rgdw3dfxTextureCache24A980[FXTEX_SIZE_CLASS_COUNT - 1] = 13;
            recTextureCounters3311AC.dwCounter0 = 1;
            recTextureCounters3311AC.dwCounter4 = 2;
            recTextureCounters3311AC.dwCounter8 = 3;
            recTextureCounters2CA27C.dwCounter0 = 4;
            recTextureCounters2CA27C.dwCounter4 = 5;
            recTextureCounters2CA27C.dwCounter8 = 6;
            recFxTexColor2CA294.recColor.fltRed = 1.0f;
            recFxTexColor2CA294.recColor.fltGreen = 2.0f;
            recFxTexColor2CA294.recColor.fltBlue = 3.0f;
            flt3dfxColor2CA2A4 = 4.0f;
            iTextureGroup1A824C = 30;
            b3dfxTexturePathState1A8148 = 1;

            Assert::AreEqual(0, ResetTextureSystem(0));

            Assert::AreEqual(0, dwTextureFlags3311A8);
            Assert::AreEqual(0, static_cast<int>(str3dfxTexturePath1A814C[0]));
            Assert::AreEqual(0, rec3dfxTextureList2CA2C4.dwCount);
            Assert::AreEqual(0, static_cast<int>(((unsigned char*)&rec3dfxTextureList2CA2C4)[FXTEX_LIST_SIZE - 1]));
            Assert::AreEqual(0, rgdw3dfxTextureCache24A980[0]);
            Assert::AreEqual(0, rgdw3dfxTextureCache24A980[FXTEX_SIZE_CLASS_COUNT - 1]);
            Assert::AreEqual(0, recTextureCounters3311AC.dwCounter0);
            Assert::AreEqual(0, recTextureCounters3311AC.dwCounter4);
            Assert::AreEqual(0, recTextureCounters3311AC.dwCounter8);
            Assert::AreEqual(0, recTextureCounters2CA27C.dwCounter0);
            Assert::AreEqual(0, recTextureCounters2CA27C.dwCounter4);
            Assert::AreEqual(0, recTextureCounters2CA27C.dwCounter8);
            Assert::AreEqual(FXTEX_MAX_COLOR, recFxTexColor2CA294.recColor.fltRed, 1e-5f);
            Assert::AreEqual(FXTEX_MAX_COLOR, recFxTexColor2CA294.recColor.fltGreen, 1e-5f);
            Assert::AreEqual(FXTEX_MAX_COLOR, recFxTexColor2CA294.recColor.fltBlue, 1e-5f);
            Assert::AreEqual(FXTEX_MAX_COLOR, flt3dfxColor2CA2A4, 1e-5f);
            Assert::AreEqual(FXTEX_STATE_DEFAULT, iTextureGroup1A824C);
            Assert::AreEqual(0, b3dfxTexturePathState1A8148);
            Assert::AreEqual((void *)TextureUpload8Bit, (void *)pfn3dfxTextureUpload1A8254);

            Assert::AreEqual(0, ResetTextureSystem(1));

            Assert::AreEqual(1, dwTextureFlags3311A8);
            Assert::AreEqual((void *)TextureUploadAlpha16Bit, (void *)pfn3dfxTextureUpload1A8254);

            Assert::AreEqual(0, ResetTextureSystem(2));

            Assert::AreEqual(2, dwTextureFlags3311A8);
            Assert::AreEqual((void *)TextureUploadAlpha16Bit, (void *)pfn3dfxTextureUpload1A8254);
        }

        static void SetupTextureUploadRecord(TextureListRecord *pRecord, void *pvDestination,
            int iTextureHeight, int iTextureWidth, int iSourceHeight, int iSourceWidth,
            int iRowStep, int iColumnStep)
        {
            memset(pRecord, 0, sizeof(TextureListRecord));
            pRecord->dwTextureHeight = iTextureHeight;
            pRecord->dwTextureWidth = iTextureWidth;
            pRecord->dwSourceHeight = iSourceHeight;
            pRecord->dwSourceWidth = iSourceWidth;
            pRecord->dwSourceRowStep = iRowStep;
            pRecord->dwSourceColumnStep = iColumnStep;
            pRecord->tSourceInfo.data = pvDestination;
        }

        static void AreUploadWordsEqual(const unsigned short *rgwExpected, const unsigned short *rgwActual, int iCount)
        {
            for (int iIndex = 0; iIndex < iCount; ++iIndex)
            {
                Assert::AreEqual(static_cast<int>(rgwExpected[iIndex]), static_cast<int>(rgwActual[iIndex]));
            }
        }

        TEST_METHOD(TextureUpload8BitWritesSourceColumnsAndClearsTheRest)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[12] = { 1, 2, 0, 0, 3, 4, 0, 0, 0, 0, 0, 0 };
            static unsigned char rgbSource[4] = { 1, 2, 3, 4 };
            static unsigned char rgbDestination[12];
            static unsigned short rgwAlphaColors[2] = { 0x1111, 0x2222 };
            TextureListRecord record;

            SetupTextureUploadRecord(&record, rgbDestination, 4, 3, 2, 2, 1, 1);
            memset(rgbDestination, 0xAA, sizeof(rgbDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUpload8Bit(&record, -1, rgwAlphaColors, rgbSource);

            for (int iIndex = 0; iIndex < 12; ++iIndex)
            {
                Assert::AreEqual(static_cast<int>(rgbExpected[iIndex]), static_cast<int>(rgbDestination[iIndex]));
            }

            Assert::AreEqual(108, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUpload8BitStepsSourceRowsByTheRecordRowStep)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[6] = { 1, 3, 5, 7, 0, 0 };
            static unsigned char rgbSource[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
            static unsigned char rgbDestination[6];
            static unsigned short rgwAlphaColors[2] = { 0x1111, 0x2222 };
            TextureListRecord record;

            SetupTextureUploadRecord(&record, rgbDestination, 2, 3, 4, 2, 2, 1);
            memset(rgbDestination, 0xAA, sizeof(rgbDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUpload8Bit(&record, -1, rgwAlphaColors, rgbSource);

            for (int iIndex = 0; iIndex < 6; ++iIndex)
            {
                Assert::AreEqual(static_cast<int>(rgbExpected[iIndex]), static_cast<int>(rgbDestination[iIndex]));
            }

            Assert::AreEqual(102, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUpload8BitUsesTheGivenHeightForTheSourceAdvance)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[6] = { 1, 3, 3, 5, 0, 0 };
            static unsigned char rgbSource[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
            static unsigned char rgbDestination[6];
            static unsigned short rgwAlphaColors[2] = { 0x1111, 0x2222 };
            TextureListRecord record;

            SetupTextureUploadRecord(&record, rgbDestination, 2, 3, 4, 2, 2, 1);
            memset(rgbDestination, 0xAA, sizeof(rgbDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUpload8Bit(&record, 2, rgwAlphaColors, rgbSource);

            for (int iIndex = 0; iIndex < 6; ++iIndex)
            {
                Assert::AreEqual(static_cast<int>(rgbExpected[iIndex]), static_cast<int>(rgbDestination[iIndex]));
            }

            Assert::AreEqual(102, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUploadAlpha16BitHalvesTheTableEntryAndSetsOpaqueAlpha)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned short rgwExpected[12] =
            {
                0x8003, 0x8004, 0, 0, 0x8005, 0x8006, 0, 0, 0, 0, 0, 0
            };
            static unsigned char rgbSource[4] = { 2, 4, 6, 8 };
            static unsigned short rgwDestination[12];
            static unsigned short rgwAlphaColors[256];
            TextureListRecord record;

            for (int iIndex = 0; iIndex < 256; ++iIndex)
            {
                rgwAlphaColors[iIndex] = static_cast<unsigned short>(2 * iIndex + 4);
            }

            SetupTextureUploadRecord(&record, rgwDestination, 4, 3, 2, 2, 1, 1);
            memset(rgwDestination, 0xAA, sizeof(rgwDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUploadAlpha16Bit(&record, -1, rgwAlphaColors, rgbSource);

            AreUploadWordsEqual(rgwExpected, rgwDestination, 12);
            Assert::AreEqual(108, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUploadIndexedAlpha16BitUsesTheWholeSourceByteAsTableIndex)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned short rgwExpected[12] =
            {
                0x8100, 0x8200, 0, 0, 0x8300, 0x8400, 0, 0, 0, 0, 0, 0
            };
            static unsigned char rgbSource[4] = { 1, 2, 3, 4 };
            static unsigned short rgwDestination[12];
            static unsigned short rgwAlphaColors[256];
            TextureListRecord record;

            for (int iIndex = 0; iIndex < 256; ++iIndex)
            {
                rgwAlphaColors[iIndex] = static_cast<unsigned short>(0x100 * iIndex);
            }

            SetupTextureUploadRecord(&record, rgwDestination, 4, 3, 2, 2, 1, 1);
            memset(rgwDestination, 0xAA, sizeof(rgwDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUploadIndexedAlpha16Bit(&record, -1, rgbSource, rgwAlphaColors);

            AreUploadWordsEqual(rgwExpected, rgwDestination, 12);
            Assert::AreEqual(108, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUpload16BitCopiesSourceWordsWithOpaqueAlpha)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned short rgwExpected[12] =
            {
                0x9234, 0xD678, 0, 0, 0x9ABC, 0xDEF0, 0, 0, 0, 0, 0, 0
            };
            static unsigned short rgwSource[4] = { 0x1234, 0x5678, 0x9ABC, 0xDEF0 };
            static unsigned short rgwDestination[12];
            static unsigned short rgwAlphaColors[2] = { 0x1111, 0x2222 };
            TextureListRecord record;

            SetupTextureUploadRecord(&record, rgwDestination, 4, 3, 2, 2, 1, 1);
            memset(rgwDestination, 0xAA, sizeof(rgwDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUpload16Bit(&record, -1, rgwSource, rgwAlphaColors);

            AreUploadWordsEqual(rgwExpected, rgwDestination, 12);
            Assert::AreEqual(108, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(TextureUpload16BitStepsSourceWordsByTheRecordRowStep)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static constexpr unsigned short rgwExpected[4] = { 0x8001, 0x8003, 0x8005, 0x8007 };
            static unsigned short rgwSource[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
            static unsigned short rgwDestination[4];
            static unsigned short rgwAlphaColors[2] = { 0x1111, 0x2222 };
            TextureListRecord record;

            SetupTextureUploadRecord(&record, rgwDestination, 2, 2, 4, 2, 2, 1);
            memset(rgwDestination, 0xAA, sizeof(rgwDestination));
            recTextureCounters2CA27C.dwCounter8 = 100;

            TextureUpload16Bit(&record, -1, rgwSource, rgwAlphaColors);

            AreUploadWordsEqual(rgwExpected, rgwDestination, 4);
            Assert::AreEqual(100, recTextureCounters2CA27C.dwCounter8);
        }

        TEST_METHOD(BuildTextureColumnsRawModeCopiesTheChainBlock)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[12] = { 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24 };
            static unsigned char rgbData[24];
            static unsigned char rgbScratch[12];
            TextureFileHeader header;

            for (int iIndex = 0; iIndex < 24; ++iIndex)
            {
                rgbData[iIndex] = static_cast<unsigned char>(iIndex + 1);
            }

            memset(&header, 0, sizeof(header));
            header.wColumnLength = 4;
            header.wColumnCount = 3;
            header.wCompressionMode = FXTEX_COMPRESSION_RAW;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 1, rgbScratch);

            AreTextureScratchEqual(rgbExpected, rgbScratch, 12);
        }

        TEST_METHOD(BuildTextureColumnsColumnTableModeCopiesTheTableColumns)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[4] = { 0xAA, 0xBB, 0xCC, 0xDD };
            static unsigned char rgbData[16];
            static unsigned char rgbScratch[4];
            TextureFileHeader header;

            WriteTextureColumnOffset(rgbData, 0, 8);
            WriteTextureColumnOffset(rgbData, 1, 10);
            rgbData[8] = 0xAA;
            rgbData[9] = 0xBB;
            rgbData[10] = 0xCC;
            rgbData[11] = 0xDD;

            memset(&header, 0, sizeof(header));
            header.wColumnLength = 2;
            header.wColumnCount = 2;
            header.wCompressionMode = FXTEX_COMPRESSION_COLUMN_TABLE;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 0, rgbScratch);

            AreTextureScratchEqual(rgbExpected, rgbScratch, 4);
        }

        TEST_METHOD(BuildTextureColumnsStartsTheTableRunAtTheChainColumnRun)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[4] = { 0x11, 0x22, 0x33, 0x44 };
            static unsigned char rgbData[24];
            static unsigned char rgbScratch[4];
            TextureFileHeader header;

            WriteTextureColumnOffset(rgbData, 0, 100);
            WriteTextureColumnOffset(rgbData, 1, 101);
            WriteTextureColumnOffset(rgbData, 2, 16);
            WriteTextureColumnOffset(rgbData, 3, 18);
            rgbData[16] = 0x11;
            rgbData[17] = 0x22;
            rgbData[18] = 0x33;
            rgbData[19] = 0x44;

            memset(&header, 0, sizeof(header));
            header.wColumnLength = 2;
            header.wColumnCount = 2;
            header.wCompressionMode = FXTEX_COMPRESSION_COLUMN_TABLE;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 1, rgbScratch);

            AreTextureScratchEqual(rgbExpected, rgbScratch, 4);
        }

        TEST_METHOD(BuildTextureColumnsRunLengthModeCopiesAPositiveTableEntryWhole)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[2] = { 0x55, 0x66 };
            static unsigned char rgbData[8];
            static unsigned char rgbScratch[2];
            TextureFileHeader header;

            WriteTextureColumnOffset(rgbData, 0, 4);
            rgbData[4] = 0x55;
            rgbData[5] = 0x66;

            memset(&header, 0, sizeof(header));
            header.wColumnLength = 2;
            header.wColumnCount = 1;
            header.wCompressionMode = FXTEX_COMPRESSION_RUN_LENGTH_TABLE;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 0, rgbScratch);

            AreTextureScratchEqual(rgbExpected, rgbScratch, 2);
        }

        TEST_METHOD(BuildTextureColumnsRunLengthModeDecodesLiteralAndRepeatRuns)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const unsigned char rgbExpected[6] = { 10, 11, 12, 0x99, 0x99, 0x99 };
            static unsigned char rgbData[16];
            static unsigned char rgbScratch[6];
            TextureFileHeader header;

            WriteTextureColumnOffset(rgbData, 0, 0x80000004u);
            rgbData[4] = 3;
            rgbData[5] = 10;
            rgbData[6] = 11;
            rgbData[7] = 12;
            rgbData[8] = 0x83;
            rgbData[9] = 0x99;

            memset(&header, 0, sizeof(header));
            header.wColumnLength = 6;
            header.wColumnCount = 1;
            header.wCompressionMode = FXTEX_COMPRESSION_RUN_LENGTH_TABLE;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 0, rgbScratch);

            AreTextureScratchEqual(rgbExpected, rgbScratch, 6);
        }

        TEST_METHOD(BuildTextureColumnsLeavesTheScratchForAnUnknownCompressionMode)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static unsigned char rgbData[16];
            static unsigned char rgbScratch[8];
            TextureFileHeader header;

            memset(rgbData, 0x5A, sizeof(rgbData));
            memset(&header, 0, sizeof(header));
            header.wColumnLength = 4;
            header.wColumnCount = 2;
            header.wCompressionMode = 2;
            memset(rgbScratch, 0xAA, sizeof(rgbScratch));

            BuildTextureColumns(&header, rgbData, 0, rgbScratch);

            for (int iIndex = 0; iIndex < 8; ++iIndex)
            {
                Assert::AreEqual(0xAA, static_cast<int>(rgbScratch[iIndex]));
            }
        }

        TEST_METHOD(SetupTextureRecordSizeBuildsASquareRecord)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 1, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 64, 64);

            Assert::AreEqual(64, record.dwTextureHeight);
            Assert::AreEqual(64, record.dwTextureWidth);
            Assert::AreEqual(64, record.dwSourceHeight);
            Assert::AreEqual(64, record.dwSourceWidth);
            Assert::AreEqual(1, record.dwSourceRowStep);
            Assert::AreEqual(1, record.dwSourceColumnStep);
            Assert::AreEqual(static_cast<int>(GR_LOD_64), static_cast<int>(record.iLodClass));
            Assert::AreEqual(static_cast<int>(GR_ASPECT_1x1), static_cast<int>(record.iAspectRatio));
            Assert::AreEqual(FXTEX_TEXTURE_FORMAT_8BIT, static_cast<int>(record.iTextureFormat));
            Assert::AreEqual(12, record.dwSizeClass);
            Assert::AreEqual(-1, record.dwTextureAddress);
            Assert::AreEqual(-1, record.dwAnimationFrame);
            Assert::AreEqual(4.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(4.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeScalesAWideTextureByItsRatio)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 1, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 8, 64);

            Assert::AreEqual(8, record.dwTextureHeight);
            Assert::AreEqual(64, record.dwTextureWidth);
            Assert::AreEqual(static_cast<int>(GR_LOD_64), static_cast<int>(record.iLodClass));
            Assert::AreEqual(static_cast<int>(GR_ASPECT_1x8), static_cast<int>(record.iAspectRatio));
            Assert::AreEqual(9, record.dwSizeClass);
            Assert::AreEqual(4.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(4.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeCutsA128SizeByTheTextScaleY)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(2, 1, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 128, 64);

            Assert::AreEqual(64, record.dwTextureHeight);
            Assert::AreEqual(64, record.dwTextureWidth);
            Assert::AreEqual(128, record.dwSourceHeight);
            Assert::AreEqual(64, record.dwSourceWidth);
            Assert::AreEqual(2, record.dwSourceRowStep);
            Assert::AreEqual(1, record.dwSourceColumnStep);
            Assert::AreEqual(static_cast<int>(GR_LOD_64), static_cast<int>(record.iLodClass));
            Assert::AreEqual(12, record.dwSizeClass);
            Assert::AreEqual(2.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(4.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeCutsA256SizeByTheTextScaleX)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 2, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 256, 256);

            Assert::AreEqual(128, record.dwTextureHeight);
            Assert::AreEqual(128, record.dwTextureWidth);
            Assert::AreEqual(2, record.dwSourceRowStep);
            Assert::AreEqual(2, record.dwSourceColumnStep);
            Assert::AreEqual(static_cast<int>(GR_LOD_128), static_cast<int>(record.iLodClass));
            Assert::AreEqual(14, record.dwSizeClass);
            Assert::AreEqual(1.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(1.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeCountsThe16BitTexelsIntoTheSizeClass)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 1, 1);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 32, 32);

            Assert::AreEqual(FXTEX_TEXTURE_FORMAT_16BIT, static_cast<int>(record.iTextureFormat));
            Assert::AreEqual(11, record.dwSizeClass);
            Assert::AreEqual(8.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(8.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeCutsAnOverWideRatioToTheEighth)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 1, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            SetupTextureRecordSize(&record, 8, 256);

            Assert::AreEqual(32, record.dwTextureHeight);
            Assert::AreEqual(256, record.dwTextureWidth);
            Assert::AreEqual(static_cast<int>(GR_LOD_256), static_cast<int>(record.iLodClass));
            Assert::AreEqual(static_cast<int>(GR_ASPECT_1x8), static_cast<int>(record.iAspectRatio));
            Assert::AreEqual(13, record.dwSizeClass);
            Assert::AreEqual(1.0f, record.fltScaleS, 1e-4f);
            Assert::AreEqual(1.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(SetupTextureRecordSizeKeepsTheFieldsForASizeTheLaddersMiss)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            TextureSizeScope sizeScope(1, 3, 0);
            TextureListRecord record;

            memset(&record, 0, sizeof(record));
            record.iLodClass = static_cast<GrLOD_t>(7);
            record.iAspectRatio = static_cast<GrAspectRatio_t>(4);
            SetupTextureRecordSize(&record, 1, 256);

            Assert::AreEqual(1, record.dwTextureHeight);
            Assert::AreEqual(85, record.dwTextureWidth);
            Assert::AreEqual(1, record.dwSourceHeight);
            Assert::AreEqual(256, record.dwSourceWidth);
            Assert::AreEqual(1, record.dwSourceRowStep);
            Assert::AreEqual(3, record.dwSourceColumnStep);
            Assert::AreEqual(7, static_cast<int>(record.iLodClass));
            Assert::AreEqual(4, static_cast<int>(record.iAspectRatio));
            Assert::AreEqual(85, record.dwSizeClass);
            Assert::AreEqual(256.0f, record.fltScaleS, 1e-3f);
            Assert::AreEqual(1.0f, record.fltScaleT, 1e-4f);
        }

        TEST_METHOD(BuildBitmapTilesBuildsTheSixBandsOfAWideBitmap)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            constexpr int iWidth = 0x300;
            constexpr int iHeight = 0x120;
            char strName[8] = "ABCDEA";
            int iHashBase = TextureNameHash(strName);

            ResetTextureSystem(0);

            std::vector<unsigned char> rgbBitmap(static_cast<size_t>(iWidth) * static_cast<size_t>(iHeight));
            for (size_t iByte = 0; iByte < rgbBitmap.size(); ++iByte)
            {
                rgbBitmap[iByte] = static_cast<unsigned char>(iByte & 0xFF);
            }
            BitmapEntry entry;
            memset(&entry, 0, sizeof(entry));

            int iResult = BuildBitmapTiles((char *)rgbBitmap.data(), &entry, iHeight, iWidth, (char *)"ABCDEF.GXA");

            Assert::AreEqual(BITMAP_DATA_SLOT_COUNT, iResult);
            Assert::IsTrue(entry.rgpiBitmapData != NULL);
            for (int iSlot = 0; iSlot < BITMAP_DATA_SLOT_COUNT; ++iSlot)
            {
                Assert::AreEqual(iSlot, entry.rgpiBitmapData[iSlot]);
            }

            Assert::AreEqual(BITMAP_DATA_SLOT_COUNT, rec3dfxTextureList2CA2C4.dwCount);
            for (int iRecord = 0; iRecord < BITMAP_DATA_SLOT_COUNT; ++iRecord)
            {
                Assert::AreEqual(iHashBase + iRecord, rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwOffset28);
                Assert::AreEqual(256, rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureHeight);
                Assert::AreEqual(iRecord < 3 ? 256 : 64, rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureWidth);
            }

            Assert::AreEqual(BITMAP_DATA_SLOT_COUNT, recTextureCounters3311AC.dwCounter0);
            Assert::AreEqual(3 * 65536 + 3 * 16384, recTextureCounters3311AC.dwCounter8);
        }

        TEST_METHOD(BuildBitmapTilesSkipsTheBandsTheBitmapSizeLeavesEmpty)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            constexpr int iWidth = 0x100;
            constexpr int iHeight = 0x100;
            char strName[8] = "ABCDEA";
            int iHashBase = TextureNameHash(strName);

            ResetTextureSystem(0);

            std::vector<unsigned char> rgbBitmap(static_cast<size_t>(iWidth) * static_cast<size_t>(iHeight), 3);
            BitmapEntry entry;
            memset(&entry, 0, sizeof(entry));

            int iResult = BuildBitmapTiles((char *)rgbBitmap.data(), &entry, iHeight, iWidth, (char *)"ABCDEF.GXA");

            Assert::AreEqual(BITMAP_DATA_SLOT_COUNT, iResult);
            Assert::IsTrue(entry.rgpiBitmapData != NULL);
            Assert::AreEqual(0, entry.rgpiBitmapData[0]);
            for (int iSlot = 1; iSlot < BITMAP_DATA_SLOT_COUNT; ++iSlot)
            {
                Assert::AreEqual(-1, entry.rgpiBitmapData[iSlot]);
            }

            Assert::AreEqual(1, rec3dfxTextureList2CA2C4.dwCount);
            Assert::AreEqual(iHashBase, rec3dfxTextureList2CA2C4.rgRecords[0].dwOffset28);
            Assert::AreEqual(256, rec3dfxTextureList2CA2C4.rgRecords[0].dwTextureHeight);
            Assert::AreEqual(256, rec3dfxTextureList2CA2C4.rgRecords[0].dwTextureWidth);
            Assert::AreEqual(1, recTextureCounters3311AC.dwCounter0);
            Assert::AreEqual(65536, recTextureCounters3311AC.dwCounter8);
        }

        TEST_METHOD(WriteTextureNameFromHashRestoresTheNameTheHashWasBuiltFrom)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            static const char *rgstrNames[] = {
                "000000",
                "a00000",
                "d02001",
                "f50000",
                "z9~_%a",
                "%%%%%%",
            };

            for (const char *strName : rgstrNames)
            {
                char strHashedName[FXTEX_NAME_LENGTH + 2];
                char strDecodedName[FXTEX_NAME_LENGTH + 2];
                int iHash;

                strcpy(strHashedName, strName);
                iHash = TextureNameHash(strHashedName);

                memset(strDecodedName, 0, sizeof(strDecodedName));
                WriteTextureNameFromHash(strDecodedName, (unsigned int)iHash);

                Assert::IsTrue(strncmp(strDecodedName, strName, FXTEX_NAME_LENGTH) == 0);
                Assert::AreEqual(FXTEX_NAME_PAD_CHARACTER, strDecodedName[FXTEX_NAME_LENGTH]);
                Assert::AreEqual('\0', strDecodedName[FXTEX_NAME_LENGTH + 1]);
            }
        }

        TEST_METHOD(WriteTextureNameFromHashPadsTheShortNameTheHashCounted)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            char strShortName[8] = "d02";
            char strPaddedName[8] = "d02%%%";
            char strDecodedName[8];

            int iShortHash = TextureNameHash(strShortName);
            int iPaddedHash = TextureNameHash(strPaddedName);

            memset(strDecodedName, 0, sizeof(strDecodedName));
            WriteTextureNameFromHash(strDecodedName, (unsigned int)iShortHash);

            Assert::AreEqual(iPaddedHash, iShortHash);
            Assert::IsTrue(strncmp(strDecodedName, "d02%%%", FXTEX_NAME_LENGTH) == 0);
            Assert::AreEqual(FXTEX_NAME_PAD_CHARACTER, strDecodedName[FXTEX_NAME_LENGTH]);
        }

        TEST_METHOD(BuildTextureGroupNameNamesTheLibraryOfTheTextureGroup)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            constexpr int GROUP_NAME_CASE_COUNT = 4;
            static const char *rgstrNames[GROUP_NAME_CASE_COUNT] = { "a00000", "b12345", "d02001", "f00000" };
            static const char *rgstrGroups[GROUP_NAME_CASE_COUNT] = { "texbsi.000", "texbsi.112", "texbsi.302", "texbsi.500" };

            int iWarningState = bTextureWarningState1A8140;
            bTextureWarningState1A8140 = 0;

            for (int iName = 0; iName < GROUP_NAME_CASE_COUNT; ++iName)
            {
                char strName[FXTEX_NAME_LENGTH + 2];
                char strGroupName[FXTEX_PATH_SIZE];

                strcpy(strName, rgstrNames[iName]);
                memset(strGroupName, 0, sizeof(strGroupName));
                BuildTextureGroupName(strGroupName, (unsigned int)TextureNameHash(strName));

                Assert::AreEqual(rgstrGroups[iName], strGroupName);
            }

            bTextureWarningState1A8140 = iWarningState;
        }
    };

    TEST_CLASS(SmackerTests)
    {
    public:
        TEST_METHOD(UseMmxOnReportsMmxAvailable)
        {
            Assert::AreEqual(static_cast<u32>(1), SmackUseMMX(1));
        }

        TEST_METHOD(UseMmxOffReportsMmxTurnedOff)
        {
            Assert::AreEqual(static_cast<u32>(0), SmackUseMMX(0));
        }

        TEST_METHOD(UseMmxTogglesBetweenOnAndOff)
        {
            Assert::AreEqual(static_cast<u32>(1), SmackUseMMX(1));
            Assert::AreEqual(static_cast<u32>(0), SmackUseMMX(0));
            Assert::AreEqual(static_cast<u32>(1), SmackUseMMX(1));
        }
    };

    TEST_CLASS(SmackerStubTests)
    {
    public:
        TEST_METHOD(StubOpenReportsFailure)
        {
            char name[] = "test.smk";

            Assert::IsTrue(SmackOpen(name, SMACKTRACKS, SMACKAUTOEXTRA) == 0);
            Assert::IsTrue(SmackBufferOpen(0, SMACKAUTOBLIT, 320, 240, 1, 1) == 0);
            Assert::IsTrue(SmackBlitOpen(SMACKBLIT1X) == 0);
        }

        TEST_METHOD(StubFramePlaybackReportsNoWork)
        {
            Assert::AreEqual(static_cast<u32>(0), SmackDoFrame(0));
            Assert::AreEqual(static_cast<u32>(0), SmackWait(0));
            Assert::AreEqual(static_cast<u32>(0), SmackToBufferRect(0, SMACKSURFACEFAST));
        }

        TEST_METHOD(StubSoundReportsNoData)
        {
            Assert::AreEqual(static_cast<u32>(0), SmackSoundInTrack(0, SMACKTRACKS));
            Assert::AreEqual(static_cast<u32>(0), SmackGetTrackData(0, 0, SMACKTRACK1));
            Assert::AreEqual(static_cast<u32>(0), SmackSoundUseDirectSound(0));
            Assert::AreEqual(static_cast<u32>(0), SmackSoundUseDW(22050, 16, 2));
        }

        TEST_METHOD(StubGetInfoReportsFailure)
        {
            char name[] = "test.smk";
            SmackInfo info;

            Assert::AreEqual(static_cast<u32>(0), SmackGetInfo(name, &info));
        }

        TEST_METHOD(StubSummaryOfANullMovieLeavesTheCallersRecordAlone)
        {
            SmackSum sum = {};
            sum.FramesPlayed = 12345u;

            SmackSummary(0, &sum);

            Assert::AreEqual(static_cast<u32>(12345u), sum.FramesPlayed);
        }

        TEST_METHOD(StubStringsReportAStubStyle)
        {
            char dest[] = "x";

            Assert::IsTrue(SmackBufferString(0, SMACKAUTOBLIT) != 0);
            Assert::AreEqual(static_cast<void*>(dest), static_cast<void*>(SmackBlitString(0, dest)));
        }
    };

    TEST_CLASS(ThreeDfxDepthFogPlaneTests)
    {
    public:
        TEST_METHOD(SetDepthRangeClampsThePairToTheBoardLimits)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetDepthRange(0.0f, 70000.0f);
            Assert::AreEqual(1.0f, flt3dfxDepthNear2BF8EC, 1e-5f);
            Assert::AreEqual(65000.0f, flt3dfxDepthFar2BF8E8, 1e-2f);

            SetDepthRange(12.5f, 500.0f);
            Assert::AreEqual(12.5f, flt3dfxDepthNear2BF8EC, 1e-5f);
            Assert::AreEqual(500.0f, flt3dfxDepthFar2BF8E8, 1e-2f);

            SetDepthRange(1.0f, 65000.0f);
            Assert::AreEqual(1.0f, flt3dfxDepthNear2BF8EC, 1e-5f);
            Assert::AreEqual(65000.0f, flt3dfxDepthFar2BF8E8, 1e-2f);
        }

        TEST_METHOD(SetFogDisableModeTurnsTheBoardFogOffAndDownloadsNoTable)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            int iTableCount = GlideSst::Current().iFogTableCount;

            Assert::AreEqual(THREEDFX_FOG_MODE_DISABLE,
                SetFog(THREEDFX_FOG_MODE_DISABLE, nullptr, 1, 0, 0.0f, 0.0f));
            Assert::AreEqual(GR_FOG_DISABLE, GlideSst::Current().iFogMode);
            Assert::AreEqual(iTableCount, GlideSst::Current().iFogTableCount);
        }

        TEST_METHOD(SetFogKeepTableModeHandsTheBoardTheTableFogModeAndKeepsTheLastTable)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            unsigned char rgbRecords[THREEDFX_FOG_TABLE_COUNT * 4];
            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                rgbRecords[iIndex * 4] = static_cast<unsigned char>(iIndex * 3 + 1);
                rgbRecords[iIndex * 4 + 1] = 0x11;
                rgbRecords[iIndex * 4 + 2] = 0x22;
                rgbRecords[iIndex * 4 + 3] = 0x33;
            }

            Assert::AreEqual(THREEDFX_FOG_MODE_FOG_LEVELS,
                SetFog(THREEDFX_FOG_MODE_FOG_LEVELS, rgbRecords, 1, 0, 0.0f, 0.0f));
            int iTableCount = GlideSst::Current().iFogTableCount;

            Assert::AreEqual(THREEDFX_FOG_MODE_DISABLE,
                SetFog(THREEDFX_FOG_MODE_DISABLE, nullptr, 1, 0, 0.0f, 0.0f));
            Assert::AreEqual(THREEDFX_FOG_MODE_KEEP_TABLE,
                SetFog(THREEDFX_FOG_MODE_KEEP_TABLE, nullptr, 1, 0, 0.0f, 0.0f));
            Assert::AreEqual(GR_FOG_WITH_TABLE, GlideSst::Current().iFogMode);
            Assert::AreEqual(iTableCount, GlideSst::Current().iFogTableCount);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(iIndex * 3 + 1, static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }
        }

        TEST_METHOD(SetFogRampModeRampsTheFogTableFromTheStartToTheEnd)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            int iTableCount = GlideSst::Current().iFogTableCount;

            Assert::AreEqual(THREEDFX_FOG_MODE_BUILD_RAMP,
                SetFog(THREEDFX_FOG_MODE_BUILD_RAMP, nullptr, 1, 0, 0.0f, 255.0f));
            Assert::AreEqual(GR_FOG_WITH_TABLE, GlideSst::Current().iFogMode);
            Assert::AreEqual(iTableCount + 1, GlideSst::Current().iFogTableCount);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(static_cast<int>((iIndex * 255.0) / 64.0),
                    static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }

            SetFog(THREEDFX_FOG_MODE_BUILD_RAMP, nullptr, 1, 0, 100.0f, 200.0f);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(static_cast<int>(100.0 + (iIndex * 100.0) / 64.0),
                    static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }
        }

        TEST_METHOD(SetFogRampModeClampsTheRampToTheByteRange)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetFog(THREEDFX_FOG_MODE_BUILD_RAMP, nullptr, 1, 0, 300.0f, 400.0f);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(THREEDFX_FOG_MAX_VALUE,
                    static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }

            SetFog(THREEDFX_FOG_MODE_BUILD_RAMP, nullptr, 1, 0, -100.0f, -36.0f);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(0, static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }
        }

        TEST_METHOD(SetFogLevelModeTakesTheFirstByteOfEveryRecord)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            unsigned char rgbRecords[THREEDFX_FOG_TABLE_COUNT * 4];
            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                rgbRecords[iIndex * 4] = static_cast<unsigned char>(iIndex * 3 + 1);
                rgbRecords[iIndex * 4 + 1] = 0x11;
                rgbRecords[iIndex * 4 + 2] = 0x22;
                rgbRecords[iIndex * 4 + 3] = 0x33;
            }

            int iTableCount = GlideSst::Current().iFogTableCount;

            Assert::AreEqual(THREEDFX_FOG_MODE_FOG_LEVELS,
                SetFog(THREEDFX_FOG_MODE_FOG_LEVELS, rgbRecords, 1, 0, 0.0f, 0.0f));
            Assert::AreEqual(GR_FOG_WITH_TABLE, GlideSst::Current().iFogMode);
            Assert::AreEqual(iTableCount + 1, GlideSst::Current().iFogTableCount);

            for (int iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                Assert::AreEqual(iIndex * 3 + 1, static_cast<int>(GlideSst::Current().rgbFogTable[iIndex]));
            }
        }

        TEST_METHOD(SetHazeParametersFillsTheHazePlaneDefaults)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetHazeParameters(1);

            Assert::AreEqual(1, dw3dfxHazeMode2BF9D0);
            Assert::AreEqual(0.0f, rec3dfxHazeParameters24A9C8.fHeight, 1e-5f);
            Assert::AreEqual(THREEDFX_PLANE_FAR, rec3dfxHazeParameters24A9C8.fFar, 1e-2f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxHazeParameters24A9C8.fAlpha, 1e-4f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxHazeParameters24A9C8.recColor.fltRed, 1e-4f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxHazeParameters24A9C8.recColor.fltGreen, 1e-4f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxHazeParameters24A9C8.recColor.fltBlue, 1e-4f);
            Assert::AreEqual(0, rec3dfxHazeParameters24A9C8.iTexture);
            Assert::AreEqual(0, rec3dfxHazeParameters24A9C8.iAnimationFrame);

            SetHazeParameters(0);
            Assert::AreEqual(0, dw3dfxHazeMode2BF9D0);
        }

        TEST_METHOD(SetSkyParametersFillsTheSkyPlaneDefaults)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            SetSkyParameters(1);

            Assert::AreEqual(1, dw3dfxSkyMode2BF9CC);
            Assert::AreEqual(0, rec3dfxSkyParameters24A9F8.iRotationIndex);
            Assert::AreEqual(0, rec3dfxSkyParameters24A9F8.iLastTick);
            Assert::AreEqual(0.0f, rec3dfxSkyParameters24A9F8.fRotationSpeed, 1e-5f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxSkyParameters24A9F8.recColor.fltRed, 1e-4f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxSkyParameters24A9F8.recColor.fltGreen, 1e-4f);
            Assert::AreEqual(THREEDFX_MAX_COLOR, rec3dfxSkyParameters24A9F8.recColor.fltBlue, 1e-4f);
            Assert::AreEqual(0.0f, rec3dfxSkyParameters24A9F8.recPan.fltX, 1e-5f);
            Assert::AreEqual(0.0f, rec3dfxSkyParameters24A9F8.recPan.fltZ, 1e-5f);
            Assert::AreEqual(0, rec3dfxSkyParameters24A9F8.iAnimationFrame);
            Assert::AreEqual(0, rec3dfxSkyParameters24A9F8.iTiltIndex);
            Assert::AreEqual(THREEDFX_SKY_HEIGHT, rec3dfxSkyParameters24A9F8.fHeight, 1e-2f);
            Assert::AreEqual(0, rec3dfxSkyParameters24A9F8.iTexture);
            Assert::AreEqual(THREEDFX_PLANE_FAR, rec3dfxSkyParameters24A9F8.fFar, 1e-2f);
            Assert::AreEqual(THREEDFX_SKY_EXTENT, rec3dfxSkyParameters24A9F8.iExtent);

            SetSkyParameters(0);
            Assert::AreEqual(0, dw3dfxSkyMode2BF9CC);
        }
    };

    TEST_CLASS(GxaDecompressTests)
    {
    public:

        static void AppendMatch(std::vector<unsigned char> &rgbyPacked, int iLength, int iOffset)
        {
            rgbyPacked.push_back(static_cast<unsigned char>((((iOffset >> 8) & 0xF) << 4) | ((iLength - 1) & 0x0F)));
            rgbyPacked.push_back(static_cast<unsigned char>(iOffset & 0xFF));
        }

        TEST_METHOD(DecompressGxaBufferCopiesLiteralsAndAMatchCopy)
        {
            static constexpr unsigned char rgbyPacked[] = {
                2, 0, 0, 0,
                0x10, 0x00,
                'A', 'B', 'C', 'D',
                0x03, 0x04
            };
            unsigned char rgbyOut[16];
            int iSize = 0;

            int *piResult = DecompressGxaBuffer((unsigned char *)rgbyPacked, (int)sizeof(rgbyPacked), rgbyOut, &iSize);

            Assert::AreEqual((intptr_t)&iSize, (intptr_t)piResult);
            Assert::AreEqual(8, iSize);
            Assert::AreEqual(std::string("ABCDABCD"), std::string((const char *)rgbyOut, 8));
        }

        TEST_METHOD(DecompressGxaBufferReachesTheWidestOffsetAndTheLongestMatch)
        {
            std::vector<unsigned char> rgbyPacked;
            std::vector<unsigned char> rgbyExpected;
            std::vector<unsigned char> rgbyOut(4111, 0);
            int k;
            int i;
            int iSize = 0;

            rgbyPacked.push_back(2);
            rgbyPacked.push_back(0);
            rgbyPacked.push_back(0);
            rgbyPacked.push_back(0);

            for (k = 0; k < 255; k++)
            {
                rgbyPacked.push_back(0);
                rgbyPacked.push_back(0);
                for (i = 0; i < 16; i++)
                {
                    unsigned char rgbByte = static_cast<unsigned char>(k * 16 + i + 1);
                    rgbyPacked.push_back(rgbByte);
                    rgbyExpected.push_back(rgbByte);
                }
            }

            rgbyPacked.push_back(0x00);
            rgbyPacked.push_back(0x80);
            for (i = 0; i < 15; i++)
            {
                unsigned char rgbByte = static_cast<unsigned char>(255 * 16 + i + 1);
                rgbyPacked.push_back(rgbByte);
                rgbyExpected.push_back(rgbByte);
            }

            AppendMatch(rgbyPacked, 16, 4095);
            for (i = 0; i < 16; i++)
            {
                rgbyExpected.push_back(rgbyExpected[static_cast<size_t>(i)]);
            }

            DecompressGxaBuffer(rgbyPacked.data(), static_cast<int>(rgbyPacked.size()), rgbyOut.data(), &iSize);

            Assert::AreEqual(4111, iSize);
            Assert::AreEqual(0, memcmp(rgbyOut.data(), rgbyExpected.data(), rgbyExpected.size()));
        }

        TEST_METHOD(DecompressGxaBufferRepeatsOneByteWithAOneOffsetMatch)
        {
            static constexpr unsigned char rgbyPacked[] = {
                2, 0, 0, 0,
                0x02, 0x00,
                'Z',
                0x0F, 0x01
            };
            unsigned char rgbyOut[32];
            int iSize = 0;

            DecompressGxaBuffer((unsigned char *)rgbyPacked, (int)sizeof(rgbyPacked), rgbyOut, &iSize);

            Assert::AreEqual(17, iSize);
            Assert::AreEqual(std::string(17, 'Z'), std::string((const char *)rgbyOut, 17));
        }

        TEST_METHOD(DecompressGxaBufferReadsANewFlagWordWhenTheBitsRunOut)
        {
            std::vector<unsigned char> rgbyPacked;
            std::vector<unsigned char> rgbyOut(20, 0);
            std::string strExpected;
            int i;
            int iSize = 0;

            rgbyPacked.push_back(2);
            rgbyPacked.push_back(0);
            rgbyPacked.push_back(0);
            rgbyPacked.push_back(0);
            for (i = 0; i < 20; i++)
            {
                if (i % 16 == 0)
                {
                    rgbyPacked.push_back(0);
                    rgbyPacked.push_back(0);
                }
                rgbyPacked.push_back(static_cast<unsigned char>('a' + i));
                strExpected += static_cast<char>('a' + i);
            }

            DecompressGxaBuffer(rgbyPacked.data(), static_cast<int>(rgbyPacked.size()), rgbyOut.data(), &iSize);

            Assert::AreEqual(20, iSize);
            Assert::AreEqual(strExpected, std::string((const char *)rgbyOut.data(), 20));
        }

        TEST_METHOD(DecompressGxaBufferCopiesARawBufferOutOfTheDestination)
        {
            unsigned char rgbyBuffer[] = { 1, 0, 0, 0, 0, 0, 0, 0 };
            unsigned char rgbyDestination[] = { 'X', 'Y', 'Z', 'W' };
            int iSize = 0;

            int *piResult = DecompressGxaBuffer(rgbyBuffer, (int)sizeof(rgbyBuffer), rgbyDestination, &iSize);

            Assert::AreEqual((intptr_t)&iSize, (intptr_t)piResult);
            Assert::AreEqual(4, iSize);
            Assert::AreEqual(0, memcmp(rgbyBuffer + 4, rgbyDestination, 4));
        }
    };

    static const unsigned char rgbyLengthLengths[16] = { 3, 2, 3, 3, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 7, 7 };
    static const unsigned char rgbyLengthCodes[16] = { 5, 3, 1, 6, 10, 2, 12, 20, 4, 24, 8, 48, 16, 32, 64, 0 };
    static const unsigned char rgbyLengthExtra[16] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8 };
    static const unsigned char rgbyOffsetLengths[64] = {
        2, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6,
        6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7,
        8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8
    };
    static const unsigned char rgbyOffsetCodes[64] = {
        3, 13, 5, 25, 9, 17, 1, 62, 30, 46, 14, 54, 22, 38, 6, 58,
        26, 42, 10, 50, 18, 34, 66, 2, 124, 60, 92, 28, 108, 44, 76, 12,
        116, 52, 84, 20, 100, 36, 68, 4, 120, 56, 88, 24, 104, 40, 72, 8,
        240, 112, 176, 48, 208, 80, 144, 16, 224, 96, 160, 32, 192, 64, 128, 0
    };

    struct GxaBitWriter
    {
        std::vector<unsigned char> rgbyData;
        int iBitCount;
        int iBitPosition;
        int iRefills;

        GxaBitWriter(int iMode, int iOffsetBits)
        {
            rgbyData.push_back(static_cast<unsigned char>(iMode));
            rgbyData.push_back(static_cast<unsigned char>(iOffsetBits));
            rgbyData.push_back(0);
            iBitCount = 0;
            iBitPosition = 0;
            iRefills = 0;
        }

        void AccountRead(int iBits)
        {
            if (iBits <= iBitCount)
            {
                iBitCount -= iBits;
            }
            else
            {
                iRefills++;
                iBitCount = 8 + iBitCount - iBits;
            }
        }

        void AppendBits(int iBits, int iValue)
        {
            for (int iBit = 0; iBit < iBits; iBit++)
            {
                size_t iIndex = 2 + (static_cast<size_t>(iBitPosition + iBit) >> 3);
                while (rgbyData.size() <= iIndex)
                {
                    rgbyData.push_back(0);
                }

                if ((iValue & (1 << iBit)) != 0)
                {
                    rgbyData[iIndex] |= static_cast<unsigned char>(1 << ((iBitPosition + iBit) & 7));
                }
            }

            iBitPosition += iBits;
        }

        void WriteBits(int iBits, int iValue)
        {
            AppendBits(iBits, iValue);
            AccountRead(iBits);
        }

        void WriteModeZeroLiteral(unsigned char byLiteral)
        {
            WriteBits(1, 0);
            WriteBits(8, (int)byLiteral);
        }

        void WriteModeOneLiteral(int iLength, int wCode)
        {
            WriteBits(1, 0);
            AppendBits(iLength, wCode);

            if (iLength <= 8)
            {
                AccountRead(iLength);
            }
            else if ((wCode & 0xFF) == 0)
            {
                AccountRead(8);
                AccountRead(iLength - 8);
            }
            else if ((wCode & 0x3F) != 0)
            {
                AccountRead(4);
                AccountRead(iLength - 4);
            }
            else
            {
                AccountRead(6);
                AccountRead(iLength - 6);
            }
        }

        void WriteMatch(int iLengthSymbol, int iExtra, int iOffsetSymbol, int iOffset, int iLength, int iOffsetBits)
        {
            WriteBits(1, 1);
            WriteBits((int)rgbyLengthLengths[iLengthSymbol], (int)rgbyLengthCodes[iLengthSymbol]);
            if (rgbyLengthExtra[iLengthSymbol] != 0)
            {
                WriteBits((int)rgbyLengthExtra[iLengthSymbol], iExtra);
            }

            WriteBits((int)rgbyOffsetLengths[iOffsetSymbol], (int)rgbyOffsetCodes[iOffsetSymbol]);
            WriteBits(iLength == 2 ? 2 : iOffsetBits, iOffset);
        }

        void WriteEnd()
        {
            WriteBits(1, 1);
            WriteBits(7, 0);
            AppendBits(8, 255);
        }

        void Finish()
        {
            while (static_cast<int>(rgbyData.size()) < 3 + iRefills)
            {
                rgbyData.push_back(0);
            }

            Assert::AreEqual(3 + iRefills, static_cast<int>(rgbyData.size()));
        }
    };

    static std::string BytesToReadableText(const unsigned char *pvBytes, int iCount)
    {
        std::string strText;
        for (int i = 0; i < iCount; i++)
        {
            unsigned char byByte = pvBytes[i];
            if (byByte >= 32 && byByte < 127)
            {
                strText += static_cast<char>(byByte);
            }
            else
            {
                strText += "<" + std::to_string(static_cast<unsigned int>(byByte)) + ">";
            }
        }

        return strText;
    }

    static std::vector<unsigned char> rgbyEngineInput;
    static std::vector<unsigned char> rgbyEngineOutput;
    static std::vector<int> rgEngineBlockSizes;
    static int iEngineInputPosition;

    static int EngineInputCallback(unsigned char *pvSource, int *piCount, GxaDecompressState *pState)
    {
        (void)pState;

        int iAvailable = static_cast<int>(rgbyEngineInput.size()) - iEngineInputPosition;
        int iCount = iAvailable < *piCount ? iAvailable : *piCount;
        if (iCount <= 0)
        {
            return 0;
        }

        memcpy(pvSource, rgbyEngineInput.data() + static_cast<size_t>(iEngineInputPosition), static_cast<size_t>(iCount));
        iEngineInputPosition += iCount;

        return iCount;
    }

    static void EngineOutputCallback(unsigned char *pvSource, int *piCount, GxaDecompressState *pState)
    {
        (void)pState;

        rgEngineBlockSizes.push_back(*piCount);
        rgbyEngineOutput.insert(rgbyEngineOutput.end(), pvSource, pvSource + static_cast<size_t>(*piCount));
    }

    static int RunEngineTest(const std::vector<unsigned char> &rgbyBlock)
    {
        static GxaDecompressWork Work;

        rgbyEngineInput = rgbyBlock;
        iEngineInputPosition = 0;
        rgbyEngineOutput.clear();
        rgEngineBlockSizes.clear();
        memset(&Work, 0, sizeof(Work));

        GxaDecompressState state;
        state.iChecksumFlag = 0;
        state.file = NULL;
        state.fileTarget = NULL;
        state.dwChecksum = 0xFFFFFFFFu;

        return RunDecompressionEngine(EngineInputCallback, EngineOutputCallback, &Work, &state);
    }

    static void ModeOneLiteralCode(int iLiteral, int *piLength, int *pwCode)
    {
        static constexpr int rgiLiterals[5] = { 0, 'A', 'B', 'C', 'D' };
        static const int rgbyLengths[5] = { 11, 6, 7, 6, 6 };
        static const int rgwCodes[5] = { 1168, 49, 84, 17, 33 };

        for (int i = 0; i < 5; i++)
        {
            if (rgiLiterals[i] == iLiteral)
            {
                *piLength = rgbyLengths[i];
                *pwCode = rgwCodes[i];
                return;
            }
        }

        Assert::Fail(L"Mode one tests only lay out the five literals their code table covers.");
    }

    TEST_CLASS(GxaEngineTests)
    {
    public:

        TEST_METHOD(DecompressEngineDecodesLiteralsAndAMatchOfARawStream)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            GxaBitWriter Writer(0, 4);
            Writer.WriteModeZeroLiteral('A');
            Writer.WriteModeZeroLiteral('B');
            Writer.WriteModeZeroLiteral('C');
            Writer.WriteModeZeroLiteral('D');
            Writer.WriteMatch(1, 0, 0, 0, 3, 4);
            Writer.WriteEnd();
            Writer.Finish();

            int iResult = RunEngineTest(Writer.rgbyData);

            Assert::AreEqual(0, iResult);
            Assert::AreEqual(1, static_cast<int>(rgEngineBlockSizes.size()));
            Assert::AreEqual(7, rgEngineBlockSizes[0]);
            Assert::AreEqual(std::string("ABCDDDD"), std::string((const char *)rgbyEngineOutput.data(), rgbyEngineOutput.size()));
        }

        TEST_METHOD(DecompressEngineDecodesCodedLiteralsThroughItsDecodeTables)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iLength;
            int wCode;

            GxaBitWriter Writer(1, 4);
            ModeOneLiteralCode('A', &iLength, &wCode);
            Writer.WriteModeOneLiteral(iLength, wCode);
            ModeOneLiteralCode('B', &iLength, &wCode);
            Writer.WriteModeOneLiteral(iLength, wCode);
            ModeOneLiteralCode(0, &iLength, &wCode);
            Writer.WriteModeOneLiteral(iLength, wCode);
            ModeOneLiteralCode('C', &iLength, &wCode);
            Writer.WriteModeOneLiteral(iLength, wCode);
            ModeOneLiteralCode('D', &iLength, &wCode);
            Writer.WriteModeOneLiteral(iLength, wCode);
            Writer.WriteMatch(1, 0, 0, 4, 3, 4);
            Writer.WriteEnd();
            Writer.Finish();

            int iResult = RunEngineTest(Writer.rgbyData);

            Assert::AreEqual(0, iResult);
            Assert::AreEqual(1, static_cast<int>(rgEngineBlockSizes.size()));
            Assert::AreEqual(8, rgEngineBlockSizes[0]);
            Assert::AreEqual(std::string("AB<0>CDAB<0>"), BytesToReadableText(rgbyEngineOutput.data(), static_cast<int>(rgbyEngineOutput.size())));
        }

        TEST_METHOD(DecompressEngineReachesTheShortestAndTheLongestMatch)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            std::string strExpected;

            GxaBitWriter Writer(0, 6);
            for (int i = 0; i < 64; i++)
            {
                unsigned char byLiteral = static_cast<unsigned char>('a' + i);
                Writer.WriteModeZeroLiteral(byLiteral);
                strExpected += static_cast<char>(byLiteral);
            }

            Writer.WriteMatch(0, 0, 15, 3, 2, 6);
            strExpected += strExpected.substr(0, 2);

            Writer.WriteMatch(15, 254, 1, 1, 518, 6);
            for (int i = 0; i < 518; i++)
            {
                strExpected += strExpected[static_cast<size_t>(i)];
            }

            Writer.WriteEnd();
            Writer.Finish();

            int iResult = RunEngineTest(Writer.rgbyData);

            Assert::AreEqual(0, iResult);
            Assert::AreEqual(1, static_cast<int>(rgEngineBlockSizes.size()));
            Assert::AreEqual(static_cast<int>(strExpected.size()), rgEngineBlockSizes[0]);
            Assert::AreEqual(strExpected, std::string((const char *)rgbyEngineOutput.data(), rgbyEngineOutput.size()));
        }

        TEST_METHOD(DecompressEngineFlushesEveryFullWindowItDecodes)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            std::string strExpected;

            GxaBitWriter Writer(0, 4);
            for (int i = 0; i < 5000; i++)
            {
                unsigned char byLiteral = static_cast<unsigned char>('a' + (i % 26));
                Writer.WriteModeZeroLiteral(byLiteral);
                strExpected += static_cast<char>(byLiteral);
            }

            Writer.WriteEnd();
            Writer.Finish();

            int iResult = RunEngineTest(Writer.rgbyData);

            Assert::AreEqual(0, iResult);
            Assert::AreEqual(2, static_cast<int>(rgEngineBlockSizes.size()));
            Assert::AreEqual(GXA_FLUSH_SIZE, rgEngineBlockSizes[0]);
            Assert::AreEqual(5000 - GXA_FLUSH_SIZE, rgEngineBlockSizes[1]);
            Assert::AreEqual(strExpected, std::string((const char *)rgbyEngineOutput.data(), rgbyEngineOutput.size()));
        }

        TEST_METHOD(DecompressEngineReportsAStreamTooSmallForItsHeader)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            std::vector<unsigned char> rgbyBlock = { 0, 4, 0, 0 };

            int iResult = RunEngineTest(rgbyBlock);

            Assert::AreEqual(3, iResult);
            Assert::AreEqual(0, static_cast<int>(rgbyEngineOutput.size()));
        }

        TEST_METHOD(DecompressEngineReportsAnOffsetBitWidthOutsideItsRange)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            std::vector<unsigned char> rgbyNarrow = { 0, GXA_MIN_OFFSET_BITS - 1, 0, 0, 0 };
            std::vector<unsigned char> rgbyWide = { 0, GXA_MAX_OFFSET_BITS + 1, 0, 0, 0 };

            Assert::AreEqual(1, RunEngineTest(rgbyNarrow));
            Assert::AreEqual(1, RunEngineTest(rgbyWide));
        }

        TEST_METHOD(DecompressEngineReportsAModeAboveTheTwoItKnows)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            std::vector<unsigned char> rgbyBlock = { 2, 4, 0, 0, 0 };

            Assert::AreEqual(2, RunEngineTest(rgbyBlock));
        }

        TEST_METHOD(DecompressEngineReportsAStreamThatRunsOutInsideAMatch)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            GxaBitWriter Writer(0, 4);
            Writer.WriteModeZeroLiteral('A');
            Writer.WriteBits(1, 1);
            Writer.Finish();

            int iResult = RunEngineTest(Writer.rgbyData);

            Assert::AreEqual(4, iResult);
            Assert::AreEqual(1, static_cast<int>(rgEngineBlockSizes.size()));
            Assert::AreEqual(1, rgEngineBlockSizes[0]);
            Assert::AreEqual(std::string("A"), std::string((const char *)rgbyEngineOutput.data(), rgbyEngineOutput.size()));
        }
    };

    TEST_CLASS(GxaChecksumTests)
    {
    public:

        TEST_METHOD(ComputeCrc32MatchesTheStandardCheckVector)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            unsigned char rgbyVector[9] = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
            int iCount = 9;
            uint32_t dwChecksum = 0xFFFFFFFFu;

            dwChecksum = ComputeCrc32(rgbyVector, &iCount, &dwChecksum);

            Assert::AreEqual(0xCBF43926u, ~dwChecksum);
        }

        TEST_METHOD(ComputeCrc32KeepsRunningAcrossChunks)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            unsigned char rgbyVector[9] = { '1', '2', '3', '4', '5', '6', '7', '8', '9' };
            int iWhole = 9;
            int iFirst = 4;
            int iSecond = 5;
            int iNone = 0;

            uint32_t dwWhole = 0xFFFFFFFFu;
            dwWhole = ComputeCrc32(rgbyVector, &iWhole, &dwWhole);

            uint32_t dwChunked = 0xFFFFFFFFu;
            dwChunked = ComputeCrc32(rgbyVector, &iFirst, &dwChunked);
            dwChunked = ComputeCrc32(rgbyVector + iFirst, &iSecond, &dwChunked);

            uint32_t dwEmpty = 0xFFFFFFFFu;
            dwEmpty = ComputeCrc32(rgbyVector, &iNone, &dwEmpty);

            Assert::AreEqual(dwWhole, dwChunked);
            Assert::AreEqual(0xFFFFFFFFu, dwEmpty);
        }

        TEST_METHOD(DecompressGxaEngineInputReadsTheFileAndChecksumsTheBlock)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iQuietFlag = b3DfxFlag1A82C8;
            b3DfxFlag1A82C8 = 1;

            FILE *file = tmpfile();
            Assert::IsNotNull(file);
            fwrite("123456789", 1, 9, file);
            fseek(file, 0, SEEK_SET);

            unsigned char rgbyBlock[9];
            memset(rgbyBlock, 0, sizeof(rgbyBlock));

            GxaDecompressState state;
            state.iChecksumFlag = 1;
            state.file = file;
            state.fileTarget = NULL;
            state.dwChecksum = 0xFFFFFFFFu;

            int iCount = 9;
            int iRead = DecompressGxaEngineInput(rgbyBlock, &iCount, &state);

            b3DfxFlag1A82C8 = iQuietFlag;

            Assert::AreEqual(9, iRead);
            Assert::AreEqual(std::string("123456789"), std::string((const char *)rgbyBlock, 9));
            Assert::AreEqual(0xCBF43926u, ~state.dwChecksum);

            fclose(file);
        }

        TEST_METHOD(DecompressGxaEngineInputLeavesTheChecksumAloneWhenTheFlagIsClear)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iQuietFlag = b3DfxFlag1A82C8;
            b3DfxFlag1A82C8 = 1;

            FILE *file = tmpfile();
            Assert::IsNotNull(file);
            fwrite("123456789", 1, 9, file);
            fseek(file, 0, SEEK_SET);

            unsigned char rgbyBlock[16];
            memset(rgbyBlock, 0, sizeof(rgbyBlock));

            GxaDecompressState state;
            state.iChecksumFlag = 0;
            state.file = file;
            state.fileTarget = NULL;
            state.dwChecksum = 0xFFFFFFFFu;

            int iCount = 16;
            int iRead = DecompressGxaEngineInput(rgbyBlock, &iCount, &state);

            b3DfxFlag1A82C8 = iQuietFlag;

            Assert::AreEqual(9, iRead);
            Assert::AreEqual(0xFFFFFFFFu, state.dwChecksum);

            fclose(file);
        }
    };

    static unsigned char rgSampleHandleStorage[16][8];

    static void SetSampleHandlesFrom(int iFirstSetHandle)
    {
        for (int iHandle = 0; iHandle < SOUND_HANDLE_COUNT; iHandle++)
        {
            rgSampleHandles205104[iHandle] = iHandle >= iFirstSetHandle
                ? static_cast<HSAMPLE>((void*)rgSampleHandleStorage[iHandle])
                : NULL;
        }
    }

    TEST_CLASS(SoundEffectTests)
    {
    public:

        TEST_METHOD(StartSoundEffectReportsNoHandleForAMissingEffect)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));
            bSoundSystemStarted1A76A8 = TRUE;
            iFirstSoundEffectHandle1A76C8 = 0;
            SetSampleHandlesFrom(0);

            SOUNDEFFECT Effect;
            memset(&Effect, 0, sizeof(Effect));

            Assert::AreEqual(-1, StartSoundEffect(NULL, 0, 0, SOUND_EFFECT_CENTER_PAN));

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(StartSoundEffectReportsNoHandleWhenTheSoundSystemIsNotStarted)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));
            bSoundSystemStarted1A76A8 = FALSE;
            iFirstSoundEffectHandle1A76C8 = 0;
            SetSampleHandlesFrom(0);

            SOUNDEFFECT Effect;
            memset(&Effect, 0, sizeof(Effect));
            Effect.Format = DIG_F_MONO_8;
            Effect.Rate = 11025;
            Effect.Length = 8;
            Effect.pvData = (char *)rgSampleHandleStorage[0];

            Assert::AreEqual(-1, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(StartSoundEffectTakesTheHandleTheSearchStartIndexNames)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));
            bSoundSystemStarted1A76A8 = TRUE;
            SetSampleHandlesFrom(0);

            SOUNDEFFECT Effect;
            memset(&Effect, 0, sizeof(Effect));
            Effect.Format = DIG_F_MONO_8;
            Effect.Rate = 11025;
            Effect.Length = 8;
            Effect.pvData = (char *)rgSampleHandleStorage[0];

            iFirstSoundEffectHandle1A76C8 = 0;
            Assert::AreEqual(0, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            iFirstSoundEffectHandle1A76C8 = 6;
            Assert::AreEqual(6, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(StartSoundEffectSkipsTheHandlesThatAreNotSet)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));
            bSoundSystemStarted1A76A8 = TRUE;
            iFirstSoundEffectHandle1A76C8 = 0;
            SetSampleHandlesFrom(6);

            SOUNDEFFECT Effect;
            memset(&Effect, 0, sizeof(Effect));
            Effect.Format = DIG_F_MONO_8;
            Effect.Rate = 11025;
            Effect.Length = 8;
            Effect.pvData = (char *)rgSampleHandleStorage[6];

            Assert::AreEqual(6, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(StartSoundEffectReportsNoHandleWhenNoHandleIsLeftToTake)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));
            bSoundSystemStarted1A76A8 = TRUE;

            SOUNDEFFECT Effect;
            memset(&Effect, 0, sizeof(Effect));
            Effect.Format = DIG_F_MONO_8;
            Effect.Rate = 11025;
            Effect.Length = 8;
            Effect.pvData = (char *)rgSampleHandleStorage[0];

            SetSampleHandlesFrom(0);
            iFirstSoundEffectHandle1A76C8 = SOUND_HANDLE_COUNT;
            Assert::AreEqual(-1, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            SetSampleHandlesFrom(SOUND_HANDLE_COUNT);
            iFirstSoundEffectHandle1A76C8 = 0;
            Assert::AreEqual(-1, StartSoundEffect(&Effect, 0, 0, SOUND_EFFECT_CENTER_PAN));

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(SetFirstSoundEffectHandleStoresTheSearchStartIndex)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iFirstHandle = iFirstSoundEffectHandle1A76C8;

            Assert::AreEqual(3, SetFirstSoundEffectHandle(3));
            Assert::AreEqual(3, iFirstSoundEffectHandle1A76C8);

            Assert::AreEqual(0, SetFirstSoundEffectHandle(0));
            Assert::AreEqual(0, iFirstSoundEffectHandle1A76C8);

            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
        }

        TEST_METHOD(CountReadySampleHandlesCountsTheHandlesFromTheSearchStartIndexOn)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int iStarted = bSoundSystemStarted1A76A8;
            int iFirstHandle = iFirstSoundEffectHandle1A76C8;
            HSAMPLE rgHandles[SOUND_HANDLE_COUNT];

            memcpy(rgHandles, rgSampleHandles205104, sizeof(rgHandles));

            bSoundSystemStarted1A76A8 = TRUE;
            SetSampleHandlesFrom(0);

            iFirstSoundEffectHandle1A76C8 = 0;
            Assert::AreEqual(SOUND_HANDLE_COUNT, CountReadySampleHandles());

            iFirstSoundEffectHandle1A76C8 = 6;
            Assert::AreEqual(SOUND_HANDLE_COUNT - 6, CountReadySampleHandles());

            SetSampleHandlesFrom(6);
            iFirstSoundEffectHandle1A76C8 = 0;
            Assert::AreEqual(SOUND_HANDLE_COUNT - 6, CountReadySampleHandles());

            bSoundSystemStarted1A76A8 = FALSE;
            Assert::AreEqual(0, CountReadySampleHandles());

            bSoundSystemStarted1A76A8 = iStarted;
            iFirstSoundEffectHandle1A76C8 = iFirstHandle;
            memcpy(rgSampleHandles205104, rgHandles, sizeof(rgHandles));
        }

        TEST_METHOD(BuildShellRecordLinksEachRecordIntoTheChainNewestFirst)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            ShellChainFixture chain;

            ShellRecord *pvFirst = BuildShellRecord("SOUP386\\COMMON.AI");
            ShellRecord *pvSecond = BuildShellRecord("SOUP386\\DEBUG.AI");

            Assert::IsNotNull(pvFirst);
            Assert::IsNotNull(pvSecond);
            Assert::AreEqual("COMMON", pvFirst->strName);
            Assert::AreEqual("DEBUG", pvSecond->strName);
            Assert::IsTrue(pvShellChain1A643C == pvSecond);
            Assert::IsTrue(pvSecond->pNext == pvFirst);
            Assert::IsTrue(pvFirst->pNext == NULL);
        }

        TEST_METHOD(BuildShellRecordClearsTheRecordItBuilds)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            ShellChainFixture chain;

            ShellRecord *pvRecord = BuildShellRecord("SOUP386\\COMMON.AI");

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvRecord->pvScriptHookBlock == NULL);
            Assert::IsTrue(pvRecord->pvScriptStart == NULL);
            Assert::IsTrue(pvRecord->pvScriptPosition == NULL);
            Assert::IsTrue(pvRecord->pvScriptExit == NULL);
            Assert::IsTrue(pvRecord->pvScriptReturnPosition == NULL);
            Assert::IsTrue(pvRecord->pvScript == NULL);
            Assert::AreEqual(0, pvRecord->iScriptWordCount);
            Assert::AreEqual(0, (int)pvRecord->bFinished);
            Assert::AreEqual(0, (int)pvRecord->bScriptRunState);
            Assert::AreEqual(0, (int)pvRecord->bScriptRunStateSaved);
        }

        TEST_METHOD(OpenShellRecordAnswersNullForADisabledShellSystemAfterFindingTheScript)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;

            strcpy(rai.Script()->strName, "COMMON");
            bShellSystemEnabled1A6444 = FALSE;

            ShellRecord *pvRecord = OpenShellRecord(Mutable("SOUP386\\COMMON.AI"));

            bShellSystemEnabled1A6444 = TRUE;

            Assert::IsTrue(pvRecord == NULL);
            Assert::IsTrue(pvShellChain1A643C == NULL);
        }

        TEST_METHOD(OpenShellRecordCopiesTheScriptWordsOfTheRecordIntoABlockOfItsOwn)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;
            intptr_t rgiLocalVariables[6] = { 0, 1, 2, 3, 4, 5 };

            rai.SetLocalVariableBlock(rgiLocalVariables);
            strcpy(rai.Script()->strName, "COMMON");
            rai.Script()->iScriptWordCount = 3;
            rai.Script()->dwLocalVariableOffset = (int)sizeof(void *);

            ShellRecord *pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::IsNotNull(pvRecord->pvScript);
            Assert::AreEqual(3, pvRecord->iScriptWordCount);

            for (int iWord = 0; iWord < 3; iWord++)
            {
                Assert::AreEqual(rgiLocalVariables[iWord + 1], ((intptr_t *)pvRecord->pvScript)[iWord],
                    L"the copied script word of the record changed");
            }
        }

        TEST_METHOD(OpenShellRecordClearsTheScriptBlockWhenTheScriptRecordHasNoWords)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;

            strcpy(rai.Script()->strName, "COMMON");
            rai.Script()->iScriptWordCount = 0;
            rai.Script()->dwLocalVariableOffset = 64;

            ShellRecord *pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvRecord->pvScript == NULL);
            Assert::AreEqual(0, pvRecord->iScriptWordCount);
        }

        TEST_METHOD(OpenShellRecordStartsTheScriptPositionOnlyWhenTheExitDiffersFromTheStart)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;

            strcpy(rai.Script()->strName, "COMMON");
            rai.Script()->pvScriptStart = (char *)0x100;
            rai.Script()->pvScriptExit = (char *)0x200;

            ShellRecord *pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvRecord->pvScriptStart == (char *)0x100);
            Assert::IsTrue(pvRecord->pvScriptExit == (char *)0x200);
            Assert::IsTrue(pvRecord->pvScriptPosition == (char *)0x100);

            rai.Script()->pvScriptExit = (char *)0x100;

            pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvRecord->pvScriptPosition == NULL);

            rai.Script()->pvScriptExit = NULL;

            pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvRecord->pvScriptPosition == NULL);
        }

        TEST_METHOD(OpenShellRecordWritesMinusOneForAScriptRecordWithNoValue)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;

            strcpy(rai.Script()->strName, "COMMON");
            rai.Script()->iUnknown41 = 0;
            rai.Script()->iUnknown49 = 7;

            ShellRecord *pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::AreEqual(-1, pvRecord->iRecordStackOffset);

            rai.Script()->iUnknown41 = 1;

            pvRecord = OpenShellRecord(Mutable("COMMON"));

            Assert::IsNotNull(pvRecord);
            Assert::AreEqual(7, pvRecord->iRecordStackOffset);
        }

        TEST_METHOD(FindRAIStripsTheArtPathAndTheAiExtensionAndUpperCasesTheNameItLooksUpBy)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;

            strcpy(rai.Script()->strName, "COMMON");

            Assert::IsTrue(FindRAI(Mutable("SOUP386\\common.ai")) == rai.Script());
            Assert::AreEqual("COMMON", strRaiRecordName192AD6);

            Assert::IsTrue(FindRAI(Mutable("COMMON.AI")) == rai.Script());
            Assert::AreEqual("COMMON", strRaiRecordName192AD6);

            Assert::IsTrue(FindRAI(Mutable("COMMON")) == rai.Script());
            Assert::AreEqual("COMMON", strRaiRecordName192AD6);
        }

        TEST_METHOD(FindRaiRecordByNameLeavesTheNameItBuildsInItsOwnBufferUpperCasingAlone)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;

            strcpy(rai.Script()->strName, "COMMON");
            strcpy(strRaiRecordName192AD6, "SENTINEL");

            Assert::IsTrue(FindRaiRecordByName(Mutable("SOUP386\\common.ai")) == rai.Script());
            Assert::AreEqual("common", strRaiRecordName192BA3);
            Assert::AreEqual("SENTINEL", strRaiRecordName192AD6);
        }

        TEST_METHOD(OpenShellAnswersTheRecordTheShellOpenBuiltForTheName)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            RaiScriptFixture rai;
            ShellChainFixture chain;

            strcpy(rai.Script()->strName, "COMMON");

            ShellRecord *pvRecord = OpenShell(NULL, Mutable("SOUP386\\COMMON.AI"));

            Assert::IsNotNull(pvRecord);
            Assert::IsTrue(pvShellChain1A643C == pvRecord);
            Assert::AreEqual("COMMON", pvRecord->strName);
        }
    };

    TEST_CLASS(VectorTests)
    {
    public:

        TEST_METHOD(AngleFromPositionDeltaAnswersTheAxisAngleOfASingleDelta)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            Assert::AreEqual(512, AngleFromPositionDelta(65536, 0));
            Assert::AreEqual(1536, AngleFromPositionDelta(-65536, 0));
            Assert::AreEqual(0, AngleFromPositionDelta(0, 65536));
            Assert::AreEqual(1024, AngleFromPositionDelta(0, -65536));
            Assert::AreEqual(0, AngleFromPositionDelta(0, 0));
        }

        TEST_METHOD(AngleFromPositionDeltaMovesTheAngleIntoTheQuadrantTheSignsName)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            Assert::AreEqual(256, AngleFromPositionDelta(512, 512));
            Assert::AreEqual(1792, AngleFromPositionDelta(-512, 512));
            Assert::AreEqual(768, AngleFromPositionDelta(512, -512));
            Assert::AreEqual(1280, AngleFromPositionDelta(-512, -512));
        }

        TEST_METHOD(AngleFromPositionDeltaScalesThePairItMeasuresIntoTheTableIndexRange)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            Assert::AreEqual(AngleFromPositionDelta(256, 256), AngleFromPositionDelta(2048, 2048));
            Assert::AreEqual(256, AngleFromPositionDelta(2048, 2048));
        }

        TEST_METHOD(NormalizeVectorScalesTheTripleToTheLengthOfOneWorldUnit)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            IntPoint recAxisVector = {65536, 0, 0};
            IntPoint recDiagonalVector = {65536, 65536, 0};
            IntPoint recZeroVector = {0, 0, 0};

            NormalizeVector(&recAxisVector);
            Assert::AreEqual(65536, recAxisVector.iX);
            Assert::AreEqual(0, recAxisVector.iY);
            Assert::AreEqual(0, recAxisVector.iZ);

            NormalizeVector(&recDiagonalVector);
            Assert::AreEqual(46341, recDiagonalVector.iX);
            Assert::AreEqual(46341, recDiagonalVector.iY);
            Assert::AreEqual(0, recDiagonalVector.iZ);

            NormalizeVector(&recZeroVector);
            Assert::AreEqual(0, recZeroVector.iX);
            Assert::AreEqual(0, recZeroVector.iY);
            Assert::AreEqual(0, recZeroVector.iZ);
        }

        TEST_METHOD(GetAngleTripleFromPositionDeltaMeasuresHeadingAndPitchOverTheOrigin)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            IntPoint recAxisPosition = {65536, 0, 0};
            IntPoint recHeightPosition = {0, 65536, 0};
            IntPoint recDepthPosition = {0, 0, 65536};

            IntPoint *precAngleTriple = GetAngleTripleFromPositionDelta(&recAxisPosition, &recVectorOrigin1A3615);
            Assert::AreEqual(0, precAngleTriple->iX);
            Assert::AreEqual(1536, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);

            precAngleTriple = GetAngleTripleFromPositionDelta(&recHeightPosition, &recVectorOrigin1A3615);
            Assert::AreEqual(1536, precAngleTriple->iX);
            Assert::AreEqual(1024, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);

            precAngleTriple = GetAngleTripleFromPositionDelta(&recDepthPosition, &recVectorOrigin1A3615);
            Assert::AreEqual(0, precAngleTriple->iX);
            Assert::AreEqual(1024, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);
        }

        TEST_METHOD(GetAngleTripleFromDirectionMeasuresTheDirectionOfTheTripleNotItsLength)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            IntPoint recDepthVector = {0, 0, 65536};
            IntPoint recShortDepthVector = {0, 0, 100};
            IntPoint recAxisVector = {65536, 0, 0};

            IntPoint *precAngleTriple = GetAngleTripleFromDirection(&recDepthVector);
            Assert::AreEqual(0, precAngleTriple->iX);
            Assert::AreEqual(1024, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);

            precAngleTriple = GetAngleTripleFromDirection(&recShortDepthVector);
            Assert::AreEqual(0, precAngleTriple->iX);
            Assert::AreEqual(1024, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);

            precAngleTriple = GetAngleTripleFromDirection(&recAxisVector);
            Assert::AreEqual(0, precAngleTriple->iX);
            Assert::AreEqual(1536, precAngleTriple->iY);
            Assert::AreEqual(0, precAngleTriple->iZ);
        }

        TEST_METHOD(RotateVectorByCameraMatrixLeavesTheVectorAloneOnThreeZeroAngles)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            int rgVector[3] = {65536, 128, -256};
            int rgAngles[3] = {0, 0, 0};

            Generate3dfxMathTables();

            RotateVectorByCameraMatrix(rgVector, rgAngles);

            Assert::AreEqual(65536, rgVector[0]);
            Assert::AreEqual(128, rgVector[1]);
            Assert::AreEqual(-256, rgVector[2]);
        }
    };

    TEST_CLASS(AnimationFrameTests)
    {
        TEST_METHOD(ReadAnimationFrameReadsTheFrameBytesInAscendingAddressOrder)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            unsigned char rgFrame[6] = {0x50, 0x01, 0x00, 0x33, 0x00, 0x00};

            Assert::AreEqual(0x000150, ReadAnimationFrame(rgFrame));
            Assert::AreEqual(21, ReadAnimationFrame(rgFrame) >> 4);
            Assert::AreEqual(0, ReadAnimationFrame(rgFrame) & 0xF);
            Assert::AreEqual(0x000033, ReadAnimationFrame(rgFrame + 3));
        }

        TEST_METHOD(WriteAnimationFrameWritesOneByteIntoEachOfTheThreeFrameBytes)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            unsigned char rgFrame[4] = {0x33, 0x00, 0x00, 0x33};
            int iFrameValue = (80 << 4) | (90 << 14);

            unsigned char *pvFrameEnd = WriteAnimationFrame(rgFrame, iFrameValue);

            Assert::AreEqual((int)(iFrameValue & 0xFF), (int)rgFrame[0]);
            Assert::AreEqual((int)((iFrameValue >> 8) & 0xFF), (int)rgFrame[1]);
            Assert::AreEqual((int)((iFrameValue >> 16) & 0xFF), (int)rgFrame[2]);
            Assert::AreEqual((int)0x33, (int)rgFrame[3]);
            Assert::AreEqual((int)(uintptr_t)(rgFrame + 3), (int)(uintptr_t)pvFrameEnd);
            Assert::AreEqual(iFrameValue, ReadAnimationFrame(rgFrame));
        }
    };

    TEST_CLASS(CollisionBlockViewLayoutTests)
    {
    public:
        TEST_METHOD(CollisionBlockViewReadsTheAnimationRecordsPositionAndMatrix)
        {
            AnimationRecord recAnimation = {};
            CollisionBlockRecord *pvBlock = (CollisionBlockRecord *)&recAnimation;

            recAnimation.pvSubBlock = (ResourceSubBlock *)(uintptr_t)0x12340;
            recAnimation.recPosition.fltX = 1.5f;
            recAnimation.recPosition.fltY = -2.25f;
            recAnimation.recPosition.fltZ = 300.0f;

            for (int iMatrix = 0; iMatrix < 9; iMatrix++)
            {
                recAnimation.rgfltMatrix2C[iMatrix] = (float)(iMatrix + 1) / 2.0f;
            }

            Assert::AreEqual((long long)(uintptr_t)recAnimation.pvSubBlock, (long long)(uintptr_t)pvBlock->pvGeometry,
                L"the collision view no longer reads the geometry out of the animation record's sub-block slot");
            Assert::AreEqual(1.5f, pvBlock->recPosition.fltX, 0.0f,
                L"the collision view no longer reads the block position out of the animation record's position triple");
            Assert::AreEqual(-2.25f, pvBlock->recPosition.fltY, 0.0f,
                L"the collision view no longer reads the block position out of the animation record's position triple");
            Assert::AreEqual(300.0f, pvBlock->recPosition.fltZ, 0.0f,
                L"the collision view no longer reads the block position out of the animation record's position triple");

            for (int iMatrix = 0; iMatrix < 9; iMatrix++)
            {
                Assert::AreEqual(recAnimation.rgfltMatrix2C[iMatrix], pvBlock->rgfltTransform[iMatrix / 3][iMatrix % 3], 0.0f,
                    L"the collision view no longer reads the transform out of the animation record's first matrix");
            }
        }

        TEST_METHOD(CollisionBlockViewKeepsTheAnimationRecordsSharedBandOffsets)
        {
            Assert::AreEqual((long long)offsetof(AnimationRecord, pvSubBlock), (long long)offsetof(CollisionBlockRecord, pvGeometry),
                L"the collision view and the animation record no longer share the geometry slot");
            Assert::AreEqual((long long)offsetof(AnimationRecord, recPosition), (long long)offsetof(CollisionBlockRecord, recPosition),
                L"the collision view and the animation record no longer share the position triple");
            Assert::AreEqual((long long)offsetof(AnimationRecord, recAngle), (long long)offsetof(CollisionBlockRecord, recAngle),
                L"the collision view and the animation record no longer share the angle triple");
            Assert::AreEqual((long long)offsetof(AnimationRecord, rgfltMatrix2C), (long long)offsetof(CollisionBlockRecord, rgfltTransform),
                L"the collision view and the animation record no longer share the first matrix");
            Assert::AreEqual((long long)offsetof(AnimationRecord, recPosition) - (long long)sizeof(void *),
                (long long)offsetof(CollisionBlockRecord, pvPackedColorList),
                L"the slot in front of the shared position triple is no longer one pointer wide in both views");

            Assert::AreEqual((long long)(80 + 5 * ((long long)sizeof(void *) - 4)), (long long)sizeof(CollisionBlockRecord),
                L"the collision view no longer grows by the five pointer slots it shares with the animation record");
        }
    };

    TEST_CLASS(CollisionVertexBlockLayoutTests)
    {
    public:
        TEST_METHOD(CollisionCornerIsTheFrameRecord)
        {
            const CollisionPolyVertexBlock *pvVertexBlock = nullptr;

            Assert::AreEqual((long long)TEXTURE_RECORD_HEADER_SIZE, (long long)offsetof(CollisionPolyVertexBlock, rgVertex),
                L"the polygon vertex block no longer opens with the texture record header the sub-block walk reads");
            Assert::AreEqual((long long)sizeof(ResourceTextureRecord), (long long)offsetof(CollisionPolyVertexBlock, rgVertex),
                L"the corners of the polygon vertex block no longer stand behind the whole texture record header");
            Assert::AreEqual((long long)sizeof(ResourceFrameRecord), (long long)sizeof(pvVertexBlock->rgVertex[0]),
                L"the corners of the polygon vertex block are no longer the frame records the sub-block walk reads");
            Assert::AreEqual((long long)TEXTURE_RECORD_HEADER_SIZE + (long long)sizeof(ResourceFrameRecord), (long long)sizeof(CollisionPolyVertexBlock),
                L"the polygon vertex block no longer grows by the same width as the frame record the sub-block open writes");
            Assert::AreEqual((long long)offsetof(ResourceTextureRecord, bFrameCount), (long long)offsetof(CollisionPolyVertexBlock, bNumberOfVertices),
                L"the polygon vertex block no longer takes its corner count out of the frame count slot of the texture record header");
        }

        TEST_METHOD(CollisionCornerWalkReadsTheFramesTheOpenWrote)
        {
            unsigned char rgBlock[sizeof(CollisionPolyVertexBlock) + 3 * sizeof(ResourceFrameRecord)] = {};
            CollisionPolyVertexBlock *pvVertexBlock = (CollisionPolyVertexBlock *)rgBlock;
            ResourceTextureRecord *pvTextureRecord = (ResourceTextureRecord *)rgBlock;
            ResourceFrameRecord *pvFrame = (ResourceFrameRecord *)(rgBlock + TEXTURE_RECORD_HEADER_SIZE);
            const int rgIndex[3] = { 5, 12, 30 };
            const unsigned long long rgPair[3] = { 0x11110, 0x11130, 0x11150 };

            pvTextureRecord->bFrameCount = 3;
            for (int iFrame = 0; iFrame < 3; iFrame++)
            {
                pvFrame[iFrame].dwVertexIndex = (unsigned int)rgIndex[iFrame];
                pvFrame[iFrame].pvUvPair = (float *)(uintptr_t)rgPair[iFrame];
            }

            Assert::AreEqual(3, (int)pvVertexBlock->bNumberOfVertices,
                L"the polygon test no longer reads the corner count out of the frame count the sub-block open walked");

            ResourceFrameRecord *pvEntry = &pvVertexBlock->rgVertex[0];
            for (int iCorner = 0; iCorner < 3; iCorner++)
            {
                Assert::AreEqual(rgIndex[iCorner], (int)pvEntry->dwVertexIndex,
                    L"the corner walk no longer reads the vertex index the sub-block open left in the corner");
                Assert::AreEqual((long long)rgPair[iCorner], (long long)(uintptr_t)pvEntry->pvUvPair,
                    L"the corner walk no longer reads the UV pair the sub-block open wrote over the offsets");
                pvEntry = pvEntry + 1;
            }

            Assert::AreEqual((long long)(pvVertexBlock->rgVertex + 3), (long long)(pvEntry),
                L"the corner walk no longer steps the stride the sub-block open built the block at");
        }
    };

    TEST_CLASS(SavedObjectRecordLayoutTests)
    {
        static long long RunSize(char *pvFirst, char *pvLast)
        {
            return (long long)(pvLast - pvFirst);
        }

        static void FillSavedRecordByOffset(SavedObjectRecord *pvSaved)
        {
            unsigned char *pvByte = (unsigned char *)pvSaved;

            for (size_t uiByte = 0; uiByte < sizeof(SavedObjectRecord); uiByte++)
            {
                pvByte[uiByte] = (unsigned char)uiByte;
            }
        }

    public:
        TEST_METHOD(RecordBodyCopyRunsMoveTheSameByteCountInBothLayouts)
        {
            ObjectRecord recObject = {};
            SavedObjectRecord recSaved = {};

            Assert::AreEqual(RunSize((char *)&recSaved.iMapGridIndex, (char *)&recSaved.dwNameBlock),
                RunSize((char *)&recObject.iMapGridIndex, (char *)&recObject.pvNameBlock), L"the copy run of the grid index changed");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown1A[0], (char *)&recSaved.dwRuntimeLocalList),
                RunSize((char *)&recObject.bSlaveId, (char *)&recObject.pvRuntimeLocalList), L"the copy run of the slave bytes changed");
            Assert::AreEqual(RunSize((char *)&recSaved.bRuntimeLocalCount, (char *)&recSaved.dwPositionBlock),
                RunSize((char *)&recObject.bRuntimeLocalCount, (char *)&recObject.pvPositionBlock), L"the copy run of the runtime local count changed");
            Assert::AreEqual(RunSize((char *)&recSaved.recPosition.iX, (char *)&recSaved.dwLocation),
                RunSize((char *)&recObject.recPosition.iX, (char *)&recObject.pvLocation), L"the copy run of the positions changed");
            Assert::AreEqual(RunSize((char *)&recSaved.wUnknown1A9, (char *)&recSaved.dwGateRecord),
                RunSize((char *)&recObject.wUnknown1A9, (char *)&recObject.pvGateRecord), L"the copy run behind the location list changed");
            Assert::AreEqual(RunSize((char *)&recSaved.bRopeId, (char *)&recSaved.dwUnknown1D4),
                RunSize((char *)&recObject.bRopeId, (char *)&recObject.pvCollideObject1D4), L"the copy run of the rope and weapon states changed");
            Assert::AreEqual(RunSize((char *)&recSaved.bDeepWaterState, (char *)&recSaved.dwNodeMap),
                RunSize((char *)&recObject.bDeepWaterState, (char *)&recObject.pvNodeMap), L"the copy run of the water states changed");
            Assert::AreEqual(RunSize((char *)&recSaved.iNodeIndex, (char *)&recSaved.dwSphere),
                RunSize((char *)&recObject.iNodeIndex, (char *)&recObject.pvSphere), L"the copy run of the node index changed");
            Assert::AreEqual(RunSize((char *)&recSaved.wSphereScaleHeader, (char *)&recSaved.dwUnknown22F),
                RunSize((char *)&recObject.iSphereScaleHeader, (char *)&recObject.pvVcollideEntries), L"the copy run of the sphere scale header changed");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown233[0], (char *)&recSaved.dwCombat),
                RunSize((char *)&recObject.iVSphereCount, (char *)&recObject.pvCombat), L"the copy run of the sphere counts changed");
            Assert::AreEqual(RunSize((char *)&recSaved.wCharacterAnimationFrame, (char *)&recSaved.dwUnknown25C),
                RunSize((char *)&recObject.wCharacterAnimationFrame, (char *)&recObject.pvAiHookBlock), L"the copy run of the animation block bytes changed");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown270[0], (char *)&recSaved.dwFamily),
                RunSize((char *)&recObject.bUnknown270, (char *)&recObject.pvFamily), L"the copy run ahead of the family record changed");
            Assert::AreEqual(RunSize((char *)&recSaved.iScriptStackOffset, (char *)&recSaved.dwStringBlock[0]),
                RunSize((char *)&recObject.iScriptStackOffset, (char *)&recObject.pbStringBlock[0]), L"the copy run of the script stack offset changed");
            Assert::AreEqual((long long)(SCRIPT_RUN_SLOT_COUNT * 4),
                RunSize((char *)&recSaved.dwScriptRunHandle[0], (char *)&recSaved.rgbUnknown2AF[0]),
                L"the saved layout no longer keeps the run handle band as six 4 byte words");
            Assert::AreEqual((long long)(SCRIPT_RUN_SLOT_COUNT * (long long)sizeof(void *)),
                RunSize((char *)recObject.rgiScriptRunHandle297, (char *)recObject.rgbScriptRunFrames2AF),
                L"the run handle band of the widened record is no longer six pointer sized slots");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown2AF[0], (char *)&recSaved + sizeof(SavedObjectRecord)),
                RunSize((char *)recObject.rgbScriptRunFrames2AF, (char *)&recObject + sizeof(ObjectRecord)),
                L"the copy run behind the run handle band changed");
            Assert::AreEqual(RunSize((char *)&recSaved.dwScriptRunHandle[0], (char *)&recSaved + sizeof(SavedObjectRecord)),
                RunSize((char *)&recSaved.dwScriptRunHandle[0], (char *)&recSaved.rgbUnknown2AF[0])
                + RunSize((char *)&recSaved.rgbUnknown2AF[0], (char *)&recSaved + sizeof(SavedObjectRecord)),
                L"the copy runs of the trailing bytes no longer cover the run of the original");
        }

        TEST_METHOD(AnimationRecordCopyRunsStopAtTheWidenedPointerSlots)
        {
            ObjectRecord recObject = {};
            SavedObjectRecord recSaved = {};

            const long long iFrontPointerSlotCount = 5;

            long long iSlotRunBeforeMatrix = RunSize((char *)&recObject.recAnimation, (char *)&recObject.recAnimation.recPosition);
            long long iRunPositionToMatrix = RunSize((char *)&recObject.recAnimation.recPosition, (char *)&recObject.recAnimation.pMatrix);
            long long iRunAfterMatrix = RunSize((char *)&recObject.recAnimation.iAnimationFrame78, (char *)&recObject.recAnimation.iUnknown90);
            long long iRunBehindRecord = RunSize((char *)&recObject.recAnimation.iUnknown90, (char *)&recObject.pvAnimationBlock);

            Assert::AreEqual(iFrontPointerSlotCount * (long long)sizeof(void *),
                iSlotRunBeforeMatrix, L"the animation record no longer carries five widened pointer slots in front of its position triple");
            Assert::AreEqual((long long)(iFrontPointerSlotCount * 4), RunSize((char *)&recSaved.dwUnknown25, (char *)&recSaved.rgbUnknown39[0]),
                L"the saved layout no longer leaves five 4 byte pointer slots in front of the position triple");

            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown39[0], (char *)&recSaved.bUnknown99), iRunPositionToMatrix, L"the copy run from the position triple to the matrix pointer changed");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknown9D[0], (char *)&recSaved.rgbUnknownB5[0]), iRunAfterMatrix, L"the copy run after the matrix pointer changed");
            Assert::AreEqual(RunSize((char *)&recSaved.rgbUnknownB5[0], (char *)&recSaved.dwUnknown0C3), iRunBehindRecord, L"the copy run behind the animation record changed");

            Assert::AreEqual(RunSize((char *)&recSaved.dwUnknown25, (char *)&recSaved.dwUnknown0C3),
                RunSize((char *)&recSaved.dwUnknown25, (char *)&recSaved.rgbUnknown39[0])
                + iRunPositionToMatrix
                + RunSize((char *)&recSaved.bUnknown99, (char *)&recSaved.rgbUnknown9D[0])
                + iRunAfterMatrix + iRunBehindRecord,
                L"the copy runs of the animation record no longer cover the run of the original, counting the pointer slots the reader leaves out between them");
        }

        TEST_METHOD(CombatRecordCopyRunsStopAtTheWidenedDialogEntrySlot)
        {
            CombatRecord recCombat = {};
            SavedCombatRecord recSaved = {};

            long long iFrontRun = RunSize((char *)&recCombat.iStamina, (char *)&recCombat.pvDialogRtxEntry);
            long long iTailRun = RunSize((char *)&recCombat.iChattiness, (char *)&recCombat.iWeaponTimer + sizeof(int));

            Assert::AreEqual(RunSize((char *)&recSaved.iStamina, (char *)&recSaved.iDialogEntrySlot), iFrontRun,
                L"the copy run of the combat record ahead of the dialog entry slot changed");
            Assert::AreEqual(RunSize((char *)&recSaved.iChattiness, (char *)&recSaved.iWeaponTimer + sizeof(int)), iTailRun,
                L"the copy run of the combat record behind the dialog entry slot changed");

            Assert::AreEqual(RunSize((char *)&recSaved.iStamina, (char *)&recSaved.iWeaponTimer + sizeof(int)),
                RunSize((char *)&recSaved.iStamina, (char *)&recSaved.iDialogEntrySlot) + 4
                + RunSize((char *)&recSaved.iChattiness, (char *)&recSaved.iWeaponTimer + sizeof(int)),
                L"the copy runs of the combat record no longer cover the run of the original, counting the 4 byte slot the reader leaves out between them");

            Assert::AreEqual(RunSize((char *)&recCombat.iStamina, (char *)&recCombat.iWeaponTimer + sizeof(int)),
                iFrontRun + (long long)sizeof(void *) + iTailRun,
                L"the copy runs of the combat record no longer cover the run of the widened record, counting the pointer sized slot the reader leaves out between them");
        }

        TEST_METHOD(AnimationRecordCopyLandsTheSavedBytesOnTheWidenedFields)
        {
            ObjectRecord recObject = {};
            SavedObjectRecord recSaved = {};
            PositionBlock recPositionBlock = {};

            const int iPositionBlockMagic = 0x5A3C7E91;

            FillSavedRecordByOffset(&recSaved);

            *(int *)(void *)&recPositionBlock = iPositionBlockMagic;
            recObject.pvNameBlock = (char *)&recPositionBlock;
            recObject.pvRuntimeLocalList = (intptr_t *)&recPositionBlock;
            recObject.pvPositionBlock = &recPositionBlock;
            recObject.recAnimation.pvSubBlock = (struct ResourceSubBlock *)&recPositionBlock;
            recObject.recAnimation.pvPositionList = (ResourceVertex *)&recPositionBlock;
            recObject.recAnimation.pvNormalList = (ResourceNormal *)&recPositionBlock;
            recObject.recAnimation.pvNormalSourceList = (ResourceUvTriple **)&recPositionBlock;
            recObject.recAnimation.pvPackedColorList = (int *)&recPositionBlock;
            recObject.pvAnimationBlock = &recObject.recAnimation;

            memcpy(&recObject.recAnimation.recPosition, recSaved.rgbUnknown39,
                (size_t)RunSize((char *)&recObject.recAnimation.recPosition, (char *)&recObject.recAnimation.pMatrix));
            memcpy(&recObject.recAnimation.iAnimationFrame78, recSaved.rgbUnknown9D,
                (size_t)RunSize((char *)&recObject.recAnimation.iAnimationFrame78, (char *)&recObject.recAnimation.iUnknown90));
            memcpy(&recObject.recAnimation.iUnknown90, recSaved.rgbUnknownB5,
                (size_t)RunSize((char *)&recObject.recAnimation.iUnknown90, (char *)&recObject.pvAnimationBlock));

            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.pvPositionBlock, L"the copy of the animation record wrote over the position block pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.pvRuntimeLocalList, L"the copy of the animation record wrote over the runtime local list pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.pvNameBlock, L"the copy of the animation record wrote over the name block pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.recAnimation.pvSubBlock, L"the copy of the animation record wrote over the animation sub-block pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.recAnimation.pvPositionList, L"the copy of the animation record wrote over the position list pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.recAnimation.pvNormalList, L"the copy of the animation record wrote over the normal list pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.recAnimation.pvNormalSourceList, L"the copy of the animation record wrote over the normal source list pointer");
            Assert::AreEqual(iPositionBlockMagic, *(int *)(void *)recObject.recAnimation.pvPackedColorList, L"the copy of the animation record wrote over the packed colour list pointer");
            Assert::AreEqual((int)(intptr_t)recObject.recAnimation.pMatrix, 0, L"the copy of the animation record wrote over the matrix pointer");

            Assert::AreEqual((int)(unsigned char)0x51, (int)*(unsigned char *)(void *)recObject.recAnimation.rgfltMatrix2C, L"the copy of the animation record landed the first matrix byte of the record onto the wrong field");
            Assert::AreEqual((int)(unsigned char)0xA1, (int)(recObject.recAnimation.iFlags & 0xFF), L"the copy of the animation record landed the animation flags of the record onto the wrong field");
            Assert::AreEqual((int)(unsigned char)0xB1, (int)(*(unsigned char *)(void *)&recObject.recAnimation.fltFrameRate), L"the copy of the animation record landed the frame rate byte of the record onto the wrong field");
            Assert::AreEqual((int)(unsigned char)0xC0, (int)((unsigned char *)(void *)&recObject.recAnimation.iUnknown98)[3], L"the copy behind the animation record landed the trailing byte of the record onto the wrong field");
            Assert::AreEqual((int)(unsigned char)0xC1, (int)recObject.b3DArtObject, L"the copy behind the animation record landed the art marker of the record onto the wrong field");
        }
    };

    static const unsigned char rgbcSavedStaticRecords[132] =
    {
        0x20, 0xED, 0xC1, 0x82, 0x4E, 0x43, 0x53, 0x48, 0x4F, 0x4C, 0x53, 0x32, 0x00, 0x00, 0x00, 0x00,
        0x47, 0x83, 0x00, 0x00, 0xC0, 0xFF, 0xFF, 0xFF, 0x2D, 0xEC, 0x00, 0x00, 0xAA, 0x78, 0x1F, 0x06,
        0x00, 0x00, 0x00, 0x00, 0x18, 0xCA, 0x37, 0xF1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10,
        0x00, 0x00, 0x00, 0x00, 0xE8, 0x35, 0xC8, 0x0E, 0x00, 0x00, 0x00, 0x00, 0xAA, 0x78, 0x1F, 0x06,
        0x00, 0x00, 0xD8, 0xEC, 0xC1, 0x82, 0x50, 0x41, 0x4C, 0x4D, 0x54, 0x52, 0x30, 0x31, 0x00, 0x00,
        0x00, 0x00, 0xF2, 0xB5, 0x00, 0x00, 0xF6, 0xFC, 0xFF, 0xFF, 0x16, 0xE9, 0x00, 0x00, 0xDA, 0x4A,
        0x63, 0x05, 0xD2, 0x1A, 0x41, 0x01, 0x4B, 0x64, 0x03, 0x0F, 0x0A, 0x08, 0xC1, 0xF7, 0x6C, 0xF0,
        0x96, 0x0D, 0x5A, 0xEA, 0xD2, 0x01, 0xAC, 0x37, 0x64, 0xF3, 0x3C, 0xFD, 0xA5, 0xF7, 0xC6, 0xFD,
        0x38, 0x05, 0x00, 0x00
    };

    TEST_CLASS(RaiScriptRecordExpansionTests)
    {
    public:
        TEST_METHOD(MapRecordExpansionScalesTheLocalVariableOffsetsToTheLiveSlots)
        {
            SavedRaiScriptRecord recSaved = {};
            RaiScriptRecord recLive = {};

            const int iLocalWordCount = 6;
            const int iSourceWordIndex = 9;

            Assert::AreEqual(165, (int)sizeof(SavedRaiScriptRecord), L"the map record layout of the map file stopped being the 165 bytes the map open reads");

            recSaved.dwOpenCount = 7;
            recSaved.dwScriptWordCount = iLocalWordCount;
            recSaved.dwLocalVariableSourceOffset = iSourceWordIndex * 4;
            recSaved.dwLocalVariableOffset = iLocalWordCount * 4;
            recSaved.dwSizeRecordIndex = 11;

            ExpandRaiScriptRecordBlock(&recLive, &recSaved, 1);

            Assert::AreEqual(iLocalWordCount * (int)sizeof(intptr_t), (int)recLive.dwLocalVariableOffset, L"the map record expansion left the local variable offset in the 4 byte words of the file, where the object open and the shell open read the block by live slot");
            Assert::AreEqual(iSourceWordIndex * (int)sizeof(intptr_t), (int)recLive.dwLocalVariableSourceOffset, L"the map record expansion left the local variable source offset in the 4 byte words of the file, where the record find steps it by one live slot per script word");
            Assert::AreEqual((int)(recLive.dwLocalVariableOffset / (int)sizeof(void *)), iLocalWordCount, L"the local variable offset the expansion answers does not name the slot the object open has to read the first local of the record from");

            Assert::AreEqual(7, recLive.iOpenCount, L"the map record expansion landed the open count onto the wrong field");
            Assert::AreEqual(iLocalWordCount, recLive.iScriptWordCount, L"the map record expansion landed the script word count onto the wrong field");
            Assert::AreEqual(11, recLive.iSizeRecordIndex, L"the map record expansion landed the size record index onto the wrong field");
        }
    };

    TEST_CLASS(MapStaticRecordExpansionTests)
    {
    public:
        TEST_METHOD(StaticRecordExpansionKeepsTheArtNameOverThePointerFields)
        {
            SavedMapStaticRecord recSaved[2];
            MapStaticRecord recLive[2] = {};

            Assert::AreEqual(66, (int)sizeof(SavedMapStaticRecord), L"the static record layout of the map file stopped being the 66 bytes the map open reads");
            Assert::AreEqual((int)sizeof(void *), (int)offsetof(MapStaticRecord, pLast), L"the art name of the live static record stopped starting at the chain link the map marker set clears");

            memcpy(recSaved, rgbcSavedStaticRecords, sizeof(recSaved));
            ExpandMapStaticRecordBlock(recLive, recSaved, 2);

            Assert::AreEqual(std::string("NCSHOLS2"), std::string((const char *)&recLive[0].pLast), L"the static record expansion cut the art name of the first static short of the eight characters the map file stores");
            Assert::AreEqual(std::string("PALMTR01"), std::string((const char *)&recLive[1].pLast), L"the static record expansion cut the art name of the second static short of the eight characters the map file stores");

            Assert::AreEqual(0, (int)(intptr_t)recLive[0].pNext, L"the static record expansion left a link in the chain link of the first static");
            Assert::AreEqual(0, (int)(intptr_t)recLive[0].pvDataBlock, L"the static record expansion left a pointer in the art frame of the first static");
            Assert::AreEqual(33607, recLive[0].recPosition.iX, L"the static record expansion landed the position of the first static onto the wrong field");
            Assert::AreEqual(-64, recLive[0].recPosition.iY, L"the static record expansion landed the position of the first static onto the wrong field");
            Assert::AreEqual(60461, recLive[0].recPosition.iZ, L"the static record expansion landed the position of the first static onto the wrong field");
            Assert::AreEqual(46578, recLive[1].recPosition.iX, L"the static record expansion landed the position of the second static onto the wrong field");
        }

        TEST_METHOD(StaticRecordArtNameBuildsThePathOfTheMapFile)
        {
            SavedMapStaticRecord recSaved[2];
            MapStaticRecord recLive[2] = {};
            char strPath[ART_PATH_SIZE];
            char strName[ART_PATH_SIZE];

            memcpy(recSaved, rgbcSavedStaticRecords, sizeof(recSaved));
            ExpandMapStaticRecordBlock(recLive, recSaved, 2);
            strcpy_s(strName, sizeof(strName), (const char *)&recLive[0].pLast);

            FxArtPathScope recArtPath("FXART\\");
            strcpy_s(strPath, sizeof(strPath), MakeFxArtPath(strName));

            Assert::AreEqual(std::string("FXART\\NCSHOLS2.3D"), std::string(strPath), L"the art path builder cut the art name of a shipped static short of the eight characters the map file stores, and built a path the map file never named");
        }

        static void FillPvoTreeChunk(char *rgbyImage)
        {
            int iValue;

            memset(rgbyImage, 0, 32);

            rgbyImage[0] = 0x03;
            iValue = 8;
            memcpy(rgbyImage + 1, &iValue, sizeof(int));
            iValue = 13;
            memcpy(rgbyImage + 5, &iValue, sizeof(int));
            iValue = 18;
            memcpy(rgbyImage + 9, &iValue, sizeof(int));

            rgbyImage[13] = 0x00;
            iValue = -1;
            memcpy(rgbyImage + 14, &iValue, sizeof(int));

            rgbyImage[18] = 0x04;
            iValue = 0;
            memcpy(rgbyImage + 19, &iValue, sizeof(int));
            iValue = 27;
            memcpy(rgbyImage + 23, &iValue, sizeof(int));

            rgbyImage[27] = 0x00;
            iValue = -1;
            memcpy(rgbyImage + 28, &iValue, sizeof(int));
        }

        TEST_METHOD(ReadPvoTreeBlockLaysTheFileRecordsIntoTheWidenedBlock)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            const int iChunkSize = 32;
            char rgbyImage[32];
            char rgbyPatchListBlock[16];
            FillPvoTreeChunk(rgbyImage);
            memset(rgbyPatchListBlock, 0, sizeof(rgbyPatchListBlock));

            PvoListState recSavedState = recPvoListState1A7386;
            int iSavedTreeBlockSize = iPvoTreeBlockSize20498C;

            FILE *file = tmpfile();
            Assert::IsNotNull(file);
            fwrite(rgbyImage, 1, iChunkSize, file);
            fseek(file, 0, SEEK_SET);

            recPvoListState1A7386.iTreeRecordCount = 4;
            recPvoListState1A7386.pTreeBlock = NULL;
            recPvoListState1A7386.pPatchListBlock = (struct PvoPatchListRecord *)rgbyPatchListBlock;
            iPvoTreeBlockSize20498C = iChunkSize;

            PvoTreeRecord *pBlock = ReadPvoTreeBlock(file, iChunkSize, &recPvoListState1A7386);
            fclose(file);
            Assert::IsNotNull(pBlock);

            recPvoListState1A7386.pTreeBlock = pBlock;
            ConvertPvoOffsetsToPointers();

            const int iFixedWidth = PVO_TREE_RECORD_MEMORY_FIXED_SIZE;
            const int iFieldWidth = PVO_TREE_RECORD_MEMORY_POINTER_SIZE;
            const int iFirstRecordSize = iFixedWidth + 2 * iFieldWidth;
            const int iNoChildRecordSize = iFixedWidth;
            const int iOneChildRecordSize = iFixedWidth + iFieldWidth;

            PvoTreeRecord *pNoChildRecord = (PvoTreeRecord *)((char *)pBlock + iFirstRecordSize);
            PvoTreeRecord *pOneChildRecord = (PvoTreeRecord *)((char *)pNoChildRecord + iNoChildRecordSize);
            PvoTreeRecord *pChildRecord = (PvoTreeRecord *)((char *)pOneChildRecord + iOneChildRecordSize);

            Assert::IsTrue(pBlock->bPatchFlagMask == 0x03, L"the tree block reader lost the mask of the first file record");
            Assert::IsTrue(pBlock->pPatchListRecord == (struct PvoPatchListRecord *)(rgbyPatchListBlock + 8), L"the tree block reader moved the patch list offset of the first file record to a place the offset reader of the module open does not add the patch list block address to");
            Assert::IsTrue(pBlock->rgpTreeRecord[0] == pNoChildRecord, L"the tree block reader left the first tree offset of the first file record at the offset of the file layout, which is past the end of the widened record it read it into");
            Assert::IsTrue(pBlock->rgpTreeRecord[1] == pOneChildRecord, L"the tree block reader left the second tree offset of the first file record at the offset of the file layout, which is past the end of the widened record it read it into");

            Assert::IsTrue(pNoChildRecord->bPatchFlagMask == 0x00, L"the tree block reader copied the mask of the second file record into the middle of the widened record before it");
            Assert::IsTrue(pNoChildRecord->pPatchListRecord == NULL, L"the tree block reader turned the -1 of the file, which says no patch list record, into a record of the patch list block");

            Assert::IsTrue(pOneChildRecord->bPatchFlagMask == 0x04, L"the tree block reader copied the mask of the third file record into the middle of the widened record before it");
            Assert::IsTrue(pOneChildRecord->pPatchListRecord == (struct PvoPatchListRecord *)rgbyPatchListBlock, L"the tree block reader lost the first patch list record of the third file record");
            Assert::IsTrue(pOneChildRecord->rgpTreeRecord[0] == pChildRecord, L"the tree block reader left the tree offset of the third file record at the offset of the file layout, which is past the end of the widened record it read it into");
            Assert::IsTrue(pChildRecord->pPatchListRecord == NULL, L"the tree block reader ran the -1 of the last file record into a patch list record");

            FreeMemory(pBlock);
            recPvoListState1A7386 = recSavedState;
            iPvoTreeBlockSize20498C = iSavedTreeBlockSize;
        }

        TEST_METHOD(WritePvoTreeBlockPacksTheWidenedBlockBackIntoTheFileRecords)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            const int iChunkSize = 32;
            char rgbyImage[32];
            char rgbyPatchListBlock[16];
            char rgbyWritten[32];
            FillPvoTreeChunk(rgbyImage);
            memset(rgbyPatchListBlock, 0, sizeof(rgbyPatchListBlock));
            memset(rgbyWritten, 0x5A, sizeof(rgbyWritten));

            PvoListState recSavedState = recPvoListState1A7386;
            int iSavedTreeBlockSize = iPvoTreeBlockSize20498C;

            FILE *file = tmpfile();
            Assert::IsNotNull(file);
            fwrite(rgbyImage, 1, iChunkSize, file);
            fseek(file, 0, SEEK_SET);

            recPvoListState1A7386.iTreeRecordCount = 4;
            recPvoListState1A7386.pTreeBlock = NULL;
            recPvoListState1A7386.pPatchListBlock = (struct PvoPatchListRecord *)rgbyPatchListBlock;
            iPvoTreeBlockSize20498C = iChunkSize;

            PvoTreeRecord *pBlock = ReadPvoTreeBlock(file, iChunkSize, &recPvoListState1A7386);
            fclose(file);
            Assert::IsNotNull(pBlock);

            recPvoListState1A7386.pTreeBlock = pBlock;
            ConvertPvoOffsetsToPointers();

            FILE *fileOut = tmpfile();
            Assert::IsNotNull(fileOut);
            ConvertPvoPointersToOffsets();
            WritePvoTreeBlock(fileOut);
            fseek(fileOut, 0, SEEK_SET);
            fread(rgbyWritten, 1, iChunkSize, fileOut);
            fclose(fileOut);

            Assert::IsTrue(memcmp(rgbyWritten, rgbyImage, iChunkSize) == 0, L"the tree block writer packed the widened records into a chunk that is not the chunk the reader laid out the block from");

            ConvertPvoOffsetsToPointers();

            const int iFixedWidth = PVO_TREE_RECORD_MEMORY_FIXED_SIZE;
            const int iFieldWidth = PVO_TREE_RECORD_MEMORY_POINTER_SIZE;
            PvoTreeRecord *pNoChildRecord = (PvoTreeRecord *)((char *)pBlock + iFixedWidth + 2 * iFieldWidth);
            PvoTreeRecord *pOneChildRecord = (PvoTreeRecord *)((char *)pNoChildRecord + iFixedWidth);
            PvoTreeRecord *pChildRecord = (PvoTreeRecord *)((char *)pOneChildRecord + iFixedWidth + iFieldWidth);

            Assert::IsTrue(pBlock->rgpTreeRecord[0] == pNoChildRecord, L"the offset reader the save runs after the tree block write left the first tree pointer of the first record short of the record it pointed at before the save");
            Assert::IsTrue(pBlock->rgpTreeRecord[1] == pOneChildRecord, L"the offset reader the save runs after the tree block write left the second tree pointer of the first record short of the record it pointed at before the save");
            Assert::IsTrue(pOneChildRecord->rgpTreeRecord[0] == pChildRecord, L"the offset reader the save runs after the tree block write left the tree pointer of the third record short of the record it pointed at before the save");
            Assert::IsTrue(pBlock->pPatchListRecord == (struct PvoPatchListRecord *)(rgbyPatchListBlock + 8), L"the offset reader the save runs after the tree block write lost the patch list record of the first record");
            Assert::IsTrue(pNoChildRecord->pPatchListRecord == NULL, L"the save wrote the -1 of the file out of the patch list field and the offset reader left it as a record of the patch list block");

            FreeMemory(pBlock);
            recPvoListState1A7386 = recSavedState;
            iPvoTreeBlockSize20498C = iSavedTreeBlockSize;
        }
    };

    TEST_CLASS(FmanSubBlockHeaderLayoutTests)
    {
    public:
        TEST_METHOD(FmanObjectDataStandsOnTheSubBlockHeaderSlots)
        {
            Assert::AreEqual((long long)sizeof(ResourceSubBlock), (long long)sizeof(FmanObjectData), L"the object data record is no longer the size of the sub-block header it stands on");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iVertexCount), (long long)offsetof(FmanObjectData, dwVertexCount), L"the vertex count slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iTextureRecordCount), (long long)offsetof(FmanObjectData, iNumberOfFaces), L"the face count slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, fRadius), (long long)offsetof(FmanObjectData, fltOffsetC), L"the radius slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iBlockCount), (long long)offsetof(FmanObjectData, dwArrayLength), L"the block count slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvBlockList), (long long)offsetof(FmanObjectData, pvBlockList), L"the block list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iAllocatedSize), (long long)offsetof(FmanObjectData, iAllocatedSize), L"the allocated size slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvCollisionRecords), (long long)offsetof(FmanObjectData, pvCollisionRecords), L"the collision record slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iCollisionRecordCount), (long long)offsetof(FmanObjectData, dwSphereAmount), L"the collision record count slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvPairList), (long long)offsetof(FmanObjectData, pvUvMap), L"the uv pair list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvSlotList), (long long)offsetof(FmanObjectData, pvSmoothPtrs), L"the uv slot list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvTripleList), (long long)offsetof(FmanObjectData, pvSmooths), L"the uv triple list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvVertexList), (long long)offsetof(FmanObjectData, pvVertices), L"the vertex list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvNormalList), (long long)offsetof(FmanObjectData, pvFNormals), L"the normal list slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iFrameRecordCount), (long long)offsetof(FmanObjectData, dwVertexSum), L"the frame record count slot moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvTextureRecordList), (long long)offsetof(FmanObjectData, pvFaces), L"the texture record list slot moved");
        }

        TEST_METHOD(FmanBuildRecordStandsOnTheSubBlockHeaderSlots)
        {
            Assert::AreEqual((long long)sizeof(ResourceSubBlock), (long long)sizeof(FmanBuildRecord), L"the built frame record is no longer the size of the sub-block header the renderer draws it through");
            Assert::AreEqual((long long)sizeof(FmanObjectData), (long long)sizeof(FmanBuildRecord), L"the frame builder no longer copies the object data header onto a record of the same size");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iVertexCount), (long long)offsetof(FmanBuildRecord, dwVertexCount), L"the vertex count slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iTextureRecordCount), (long long)offsetof(FmanBuildRecord, iNumberOfFaces), L"the face count slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, fRadius), (long long)offsetof(FmanBuildRecord, fltOffsetC), L"the radius slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iBlockCount), (long long)offsetof(FmanBuildRecord, dwArrayLength), L"the block count slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvBlockList), (long long)offsetof(FmanBuildRecord, pObjectArray), L"the block list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iAllocatedSize), (long long)offsetof(FmanBuildRecord, iAllocatedSize), L"the allocated size slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvCollisionRecords), (long long)offsetof(FmanBuildRecord, pvCollisionRecords), L"the collision record slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iCollisionRecordCount), (long long)offsetof(FmanBuildRecord, dwSphereAmount), L"the collision record count slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvPairList), (long long)offsetof(FmanBuildRecord, pvUvMap), L"the uv pair list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvSlotList), (long long)offsetof(FmanBuildRecord, pvSmoothPtrs), L"the uv slot list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvUvTripleList), (long long)offsetof(FmanBuildRecord, pvSmooths), L"the uv triple list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvVertexList), (long long)offsetof(FmanBuildRecord, pvVertices), L"the vertex list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvNormalList), (long long)offsetof(FmanBuildRecord, pvNormals), L"the normal list slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, iFrameRecordCount), (long long)offsetof(FmanBuildRecord, dwVertexSum), L"the frame record count slot of the built frame moved");
            Assert::AreEqual((long long)offsetof(ResourceSubBlock, pvTextureRecordList), (long long)offsetof(FmanBuildRecord, pvFaces), L"the texture record list slot of the built frame moved");
        }

        TEST_METHOD(FmanObjectArrayStandsOnTheSubBlockRecordSlots)
        {
            Assert::AreEqual((long long)sizeof(SubBlockRecord), (long long)sizeof(FmanObjectArray), L"the vertex and normal array pair of a built frame is no longer the size of the block list record the fill light draw reads it as");
            Assert::AreEqual((long long)offsetof(SubBlockRecord, pvVertices), (long long)offsetof(FmanObjectArray, pvVertices), L"the vertex list slot of the block record moved");
            Assert::AreEqual((long long)offsetof(SubBlockRecord, pvNormals), (long long)offsetof(FmanObjectArray, pvNormals), L"the normal list slot of the block record moved");
            Assert::AreEqual((long long)offsetof(SubBlockRecord, iUnknown008), (long long)offsetof(FmanObjectArray, dwOffset8), L"the first unknown slot of the block record moved");
            Assert::AreEqual((long long)offsetof(SubBlockRecord, iUnknown00C), (long long)offsetof(FmanObjectArray, dwOffset12), L"the second unknown slot of the block record moved");
        }

        TEST_METHOD(BuildFmanFrameRecordCopyAnswersTheBlocksTheRenderPathReads)
        {
            FmanObjectData recData = {};
            FmanBuildRecord recFrame = {};

            FmanUvPair recUvPair;
            FmanFaceRecord recFaceRecord;
            FmanVertex recVertex;
            FmanNormal recNormal;
            FmanObjectArray recObjectArray;
            FmanBuildRecord recBuilt;

            recData.dwVertexCount = 13;
            recData.iNumberOfFaces = 7;
            recData.fltOffsetC = 4.25f;
            recData.dwArrayLength = 3;
            recData.pvUvMap = &recUvPair;
            recData.pvFaces = &recFaceRecord;
            recData.pvVertices = &recVertex;
            recData.pvFNormals = &recNormal;
            recData.dwVertexSum = 11;

            memcpy(&recFrame, &recData, sizeof(FmanBuildRecord));

            recFrame.dwArrayLength = 1;
            recFrame.iAllocatedSize = 0;
            recFrame.pObjectArray = &recObjectArray;
            recFrame.pvVertices = &recVertex + 1;
            recFrame.pvNormals = &recNormal + 1;
            recBuilt = recFrame;

            ResourceSubBlock *pvSubBlock = (ResourceSubBlock *)&recBuilt;

            Assert::AreEqual(recFrame.dwVertexCount, pvSubBlock->iVertexCount, L"the draw no longer reads the vertex count of the built frame off the slot the header copy moved it to");
            Assert::AreEqual(recFrame.iNumberOfFaces, pvSubBlock->iTextureRecordCount, L"the draw no longer reads the face count of the built frame off the slot the header copy moved it to");
            Assert::AreEqual(recFrame.fltOffsetC, pvSubBlock->fRadius, L"the draw no longer reads the radius of the built frame off the slot the header copy moved it to");
            Assert::AreEqual(recFrame.dwArrayLength, pvSubBlock->iBlockCount, L"the frame builder no longer answers its one block record on the block count slot the draw walks it through");
            Assert::AreEqual((intptr_t)recFrame.pvVertices, (intptr_t)pvSubBlock->pvVertexList, L"the frame builder no longer answers its vertex list on the slot the draw reads the frame's positions from");
            Assert::AreEqual((intptr_t)recFrame.pvNormals, (intptr_t)pvSubBlock->pvNormalList, L"the frame builder no longer answers its normal list on the slot the draw reads it from");
            Assert::AreEqual((intptr_t)recFrame.pObjectArray, (intptr_t)pvSubBlock->pvBlockList, L"the frame builder no longer answers its block record on the slot the fill light draw reads the frame's lists from");
            Assert::AreEqual((intptr_t)recFrame.pvFaces, (intptr_t)pvSubBlock->pvTextureRecordList, L"the header copy no longer carries the face block of the object onto the slot the draw walks the frame's texture records through");
            Assert::AreEqual((intptr_t)recFrame.pvUvMap, (intptr_t)pvSubBlock->pvUvPairList, L"the header copy no longer carries the uvmap block of the object onto the slot the draw reads its uv pairs from");
            Assert::AreEqual(recFrame.dwVertexSum, pvSubBlock->iFrameRecordCount, L"the header copy no longer carries the vertex total onto the slot the draw sizes its color list from");
        }
    };

    TEST_CLASS(RandomGeneratorTests)
    {
    public:
        TEST_METHOD(WatcomRandAnswersTheDrawSequenceTheOriginalDrew)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            const int rgExpectedDraws[] = { 16838, 5758, 10113, 17515, 31051, 5627, 23010, 7419, 16212 };

            srand_(1);

            for (int i = 0; i < 9; i++)
            {
                Assert::AreEqual(rgExpectedDraws[i], rand_(), L"the random generator answers a draw the original executable's generator did not answer at the same point of its sequence");
            }
        }

        TEST_METHOD(FlashBitmapPickAnswersTheFirstBitmapOnItsFirstDraw)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            const int rgExpectedIndices[] = { 0, 0, 1, 3, 3, 3, 2, 3, 4 };

            srand_(1);

            for (int i = 0; i < 9; i++)
            {
                Assert::AreEqual(rgExpectedIndices[i], GetLimitedRandomNumber(6), L"the world flash pick answers a bitmap index the original executable's pick did not answer at the same point of the draw sequence");
            }
        }
    };

    TEST_CLASS(TextClampTests)
    {
    public:
        TEST_METHOD(TextClampsKeepAnInLayoutPositionAndPullAPastLimitPositionBack)
        {
            std::lock_guard<std::mutex> lock(SharedStateLock);

            FontSystemState recState;
            recState.Save();

            recScreenGeometry2006DC.iHeight = 640;
            recScreenGeometry2006DC.iWidth = 480;
            recScreenScale1A6E65.fltX = 1.0f;
            recScreenScale1A6E65.fltY = 1.0f;

            Assert::AreEqual(32, ClampTextX(32), L"the x clamp moved a text position inside the layout to the layout limit");
            Assert::AreEqual(448, ClampTextY(448), L"the y clamp moved a text position inside the layout to the layout limit");
            Assert::AreEqual(640, ClampTextX(700), L"the x clamp left a text position past the layout limit where it was");
            Assert::AreEqual(480, ClampTextY(600), L"the y clamp left a text position past the layout limit where it was");
            Assert::AreEqual(0, ClampTextX(-5), L"the x clamp did not pull a negative text position to the layout origin");
            Assert::AreEqual(0, ClampTextY(-1), L"the y clamp did not pull a negative text position to the layout origin");

            recScreenScale1A6E65.fltX = 1.5f;
            recScreenScale1A6E65.fltY = 2.0f;

            Assert::AreEqual(426, ClampTextX(500), L"the x clamp did not divide the layout limit by the scale factor and chop it to the layout position");
            Assert::AreEqual(240, ClampTextY(300), L"the y clamp did not divide the layout limit by the scale factor and chop it to the layout position");

            recState.Restore();
        }

        TEST_METHOD(ObjectVariableTableOffsetsReachTheFieldsTheRecordWalkRunsOn)
        {
            struct OriginalObjectVariableRecord
            {
                const char *strName;
                int wOffset;
                const char *strType;
                unsigned char bWidth;
            };

            static const OriginalObjectVariableRecord rgOriginalObjectVariableRecords[] = {
                { "address", 0, "x", 4 },
                { "next", 0, "O", 4 },
                { "list", 4, "O", 4 },
                { "parent", 8, "O", 4 },
                { "linked", 12, "O", 4 },
                { "grid", 16, "d", 4 },
                { "id", 20, "w", 2 },
                { "name", 22, "A", 4 },
                { "ftype", 26, "b", 1 },
                { "sflags", 27, "b", 1 },
                { "runtime_local_list", 28, "D", 4 },
                { "runtime_locals", 193, "b", 1 },
                { "extra", 33, "D", 4 },
                { "object_data", 37, "od", 156 },
                { "static_data", 193, "b", 1 },
                { "loaded_matrix", 194, "b", 1 },
                { "data", 195, "B", 4 },
                { "header", 199, "B", 4 },
                { "pos.vx", 203, "d", 4 },
                { "pos.vy", 207, "d", 4 },
                { "pos.vz", 211, "d", 4 },
                { "slave_pos.vx", 215, "d", 4 },
                { "slave_pos.vy", 219, "d", 4 },
                { "slave_pos.vz", 223, "d", 4 },
                { "last_slave_pos.vx", 227, "d", 4 },
                { "last_slave_pos.vy", 231, "d", 4 },
                { "last_slave_pos.vz", 235, "d", 4 },
                { "start_pos.vx", 239, "d", 4 },
                { "start_pos.vy", 243, "d", 4 },
                { "start_pos.vz", 247, "d", 4 },
                { "last_pos.vx", 251, "d", 4 },
                { "last_pos.vy", 255, "d", 4 },
                { "last_pos.vz", 259, "d", 4 },
                { "last_valid_flag", 263, "b", 1 },
                { "last_valid_pos.vx", 264, "d", 4 },
                { "last_valid_pos.vy", 268, "d", 4 },
                { "last_valid_pos.vz", 272, "d", 4 },
                { "angle.vx", 288, "d", 4 },
                { "angle.vy", 292, "d", 4 },
                { "angle.vz", 296, "d", 4 },
                { "slave_angle.vx", 300, "d", 4 },
                { "slave_angle.vy", 304, "d", 4 },
                { "slave_angle.vz", 308, "d", 4 },
                { "last_slave_angle.vx", 312, "d", 4 },
                { "last_slave_angle.vy", 316, "d", 4 },
                { "last_slave_angle.vz", 320, "d", 4 },
                { "start_angle.vx", 324, "d", 4 },
                { "start_angle.vy", 328, "d", 4 },
                { "start_angle.vz", 332, "d", 4 },
                { "last_angle.vx", 336, "d", 4 },
                { "last_angle.vy", 340, "d", 4 },
                { "last_angle.vz", 344, "d", 4 },
                { "move.vx", 348, "d", 4 },
                { "move.vy", 352, "d", 4 },
                { "move.vz", 356, "d", 4 },
                { "ov.vx", 360, "d", 4 },
                { "ov.vy", 364, "d", 4 },
                { "ov.vz", 368, "d", 4 },
                { "size", 372, "Z", 4 },
                { "location", 421, "D", 4 },
                { "yangle_change", 425, "w", 2 },
                { "rope", 427, "R", 4 },
                { "rope_id", 431, "b", 1 },
                { "rope_wait", 432, "b", 1 },
                { "slide_flag", 433, "b", 1 },
                { "fall_flag", 434, "b", 1 },
                { "jump_flag", 435, "b", 1 },
                { "extra_flag", 436, "b", 1 },
                { "extra_time", 437, "b", 1 },
                { "action_flag", 438, "d", 4 },
                { "action", 442, "d", 4 },
                { "action_time", 446, "b", 1 },
                { "arms_time", 447, "b", 1 },
                { "jump_time", 448, "b", 1 },
                { "jump_height", 449, "b", 1 },
                { "origin", 450, "d", 4 },
                { "origin_time", 454, "b", 1 },
                { "origin_accum", 455, "d", 4 },
                { "last_direction", 459, "b", 1 },
                { "move_counter", 460, "b", 1 },
                { "last_collide", 461, "b", 1 },
                { "last_collide_count", 465, "b", 1 },
                { "under_object", 468, "O", 4 },
                { "under_surface", 476, "b", 1 },
                { "surface_time", 477, "b", 1 },
                { "ai_type", 478, "b", 1 },
                { "ai_mode", 479, "b", 1 },
                { "ai_delay", 480, "b", 1 },
                { "ai_var1", 481, "w", 2 },
                { "ai_var2", 483, "w", 2 },
                { "ai_length", 485, "d", 4 },
                { "node_map", 489, "N", 4 },
                { "node", 493, "d", 4 },
                { "dnode", 497, "d", 4 },
                { "fdnode", 505, "d", 4 },
                { "weapon_drawn", 509, "b", 1 },
                { "torch_timer", 510, "b", 1 },
                { "hand_item", 512, "b", 1 },
                { "hand_pos.vx", 513, "d", 4 },
                { "hand_pos.vy", 517, "d", 4 },
                { "hand_pos.vz", 521, "d", 4 },
                { "hand_angle.vx", 525, "d", 4 },
                { "hand_angle.vy", 529, "d", 4 },
                { "hand_angle.vz", 533, "d", 4 },
                { "grip[0]", 537, "w", 2 },
                { "grip[1]", 539, "w", 2 },
                { "scabbard[0]", 541, "w", 2 },
                { "scabbard[1]", 543, "w", 2 },
                { "sphere_object", 545, "S", 4 },
                { "fsphere_heap", 553, "D", 4 },
                { "fspheres", 557, "w", 2 },
                { "active", 567, "b", 1 },
                { "hide", 568, "b", 1 },
                { "dead", 569, "b", 1 },
                { "invisible", 570, "b", 1 },
                { "combat", 571, "C", 4 },
                { "light", 575, "L", 4 },
                { "flat", 579, "F", 4 },
                { "anim", 583, "M", 4 },
                { "anim_list", 587, "W", 4 },
                { "frame", 591, "w", 2 },
                { "handle", 593, "w", 2 },
                { "last_frame", 595, "w", 2 },
                { "last_handle", 597, "w", 2 },
                { "panic_group", 599, "w", 2 },
                { "message_index", 601, "b", 1 },
                { "broadcast_index", 602, "b", 1 },
                { "anchor", 603, "b", 1 },
                { "hook_data", 604, "B", 4 },
                { "script_data", 608, "B", 4 },
                { "script_int", 612, "B", 4 },
                { "script_pc", 616, "B", 4 },
                { "script_return", 620, "B", 4 },
                { "script_rv", 624, "b", 1 },
                { "script_ret_rv", 625, "b", 1 },
                { "attribute", 626, "B", 4 },
                { "local_index", 630, "d", 4 },
                { "string_index", 634, "d", 4 },
                { "disable_script", 638, "b", 1 },
                { "task[0]", 639, "B", 4 },
                { "task[1]", 643, "B", 4 },
                { "task[2]", 647, "B", 4 },
                { "task[3]", 651, "B", 4 },
                { "task[4]", 655, "B", 4 },
                { "task[5]", 659, "B", 4 },
                { "task_variable[0]", 663, "d", 4 },
                { "task_variable[1]", 667, "d", 4 },
                { "task_variable[2]", 671, "d", 4 },
                { "task_variable[3]", 675, "d", 4 },
                { "task_variable[4]", 679, "d", 4 },
                { "task_variable[5]", 683, "d", 4 },
                { "task_status[0]", 687, "b", 1 },
                { "task_status[1]", 688, "b", 1 },
                { "task_status[2]", 689, "b", 1 },
                { "task_status[3]", 690, "b", 1 },
                { "task_status[4]", 691, "b", 1 },
                { "task_status[5]", 692, "b", 1 },
                { "task_pause[0]", 693, "b", 1 },
                { "task_pause[1]", 694, "b", 1 },
                { "task_pause[2]", 695, "b", 1 },
                { "task_pause[3]", 696, "b", 1 },
                { "task_pause[4]", 697, "b", 1 },
                { "task_pause[5]", 698, "b", 1 },
                { "task_timer[0]", 699, "w", 2 },
                { "task_timer[1]", 701, "w", 2 },
                { "task_timer[2]", 703, "w", 2 },
                { "task_timer[3]", 705, "w", 2 },
                { "task_timer[4]", 707, "w", 2 },
                { "task_timer[5]", 709, "w", 2 },
                { "task_variable2[0]", 711, "d", 4 },
                { "task_variable2[1]", 715, "d", 4 },
                { "task_variable2[2]", 719, "d", 4 },
                { "task_variable2[3]", 723, "d", 4 },
                { "task_variable2[4]", 727, "d", 4 },
                { "task_variable2[5]", 731, "d", 4 },
                { "task_variable3[0]", 735, "d", 4 },
                { "task_variable3[1]", 739, "d", 4 },
                { "task_variable3[2]", 743, "d", 4 },
                { "task_variable3[3]", 747, "d", 4 },
                { "task_variable3[4]", 751, "d", 4 },
                { "task_variable3[5]", 755, "d", 4 },
                { "task_variable4[0]", 759, "d", 4 },
                { "task_variable4[1]", 763, "d", 4 },
                { "task_variable4[2]", 767, "d", 4 },
                { "task_variable4[3]", 771, "d", 4 },
                { "task_variable4[4]", 775, "d", 4 },
                { "task_variable4[5]", 779, "d", 4 },
                { "anim.address", 0, "Mx", 4 },
                { "anim.current", 0, "Mw", 2 },
                { "anim.next", 2, "Mw", 2 },
                { "anim.next_speed", 4, "Mb", 1 },
                { "anim.frame", 5, "Mw", 2 },
                { "anim.speed", 7, "Mb", 1 },
                { "anim.speed_count", 8, "Mb", 1 },
                { "anim.stop_flag", 10, "Mb", 1 },
                { "anim.halt_flag", 11, "Mb", 1 },
                { "anim.hold_flag", 12, "Mb", 1 },
                { "anim.rep_count", 13, "Mb", 1 },
                { "anim.rewind_flag", 14, "Mb", 1 },
                { "anim.loop_count", 15, "Mb", 1 },
                { "anim.sound_handle", 16, "Mb", 1 },
                { "anim.real_frame", 17, "Mb", 1 },
                { "anim.max_group", 18, "Mb", 1 },
                { "anim.pos.vx", 19, "Mw", 2 },
                { "anim.pos.vy", 21, "Mw", 2 },
                { "anim.pos.vz", 23, "Mw", 2 },
                { "anim.angle.vx", 25, "Mw", 2 },
                { "anim.angle.vy", 27, "Mw", 2 },
                { "anim.angle.vz", 29, "Mw", 2 },
                { "anim.last_angle.vx", 31, "Mw", 2 },
                { "anim.last_angle.vy", 33, "Mw", 2 },
                { "anim.last_angle.vz", 35, "Mw", 2 },
                { "size.address", 0, "Zx", 4 },
                { "size.orientation", 0, "Zb", 1 },
                { "size.size.vx", 1, "Zd", 4 },
                { "size.size.vy", 5, "Zd", 4 },
                { "size.size.vz", 9, "Zd", 4 },
                { "size.pos.vx", 13, "Zd", 4 },
                { "size.pos.vy", 17, "Zd", 4 },
                { "size.pos.vz", 21, "Zd", 4 },
                { "size.psize.vx", 25, "Zd", 4 },
                { "size.psize.vy", 29, "Zd", 4 },
                { "size.psize.vz", 33, "Zd", 4 },
                { "size.msize.vx", 37, "Zd", 4 },
                { "size.msize.vy", 41, "Zd", 4 },
                { "size.msize.vz", 45, "Zd", 4 },
            };

            const int iOriginalRecordCount = (int)(sizeof(rgOriginalObjectVariableRecords) / sizeof(rgOriginalObjectVariableRecords[0]));
            std::vector<std::wstring> rgstrProblems;

            Assert::AreEqual(OBJECT_VARIABLE_TABLE_RECORD_COUNT - 1, iOriginalRecordCount,
                             L"the object variable table recorded from the executable has a different entry count than the table array of the source holds");
            Assert::IsTrue(rgObjectVariableTable1A5015[OBJECT_VARIABLE_TABLE_RECORD_COUNT - 1].strName == nullptr,
                           L"the object variable table of the source does not end on the entry with the NULL name");

            for (int iIndex = 0; iIndex < iOriginalRecordCount; ++iIndex)
            {
                const OriginalObjectVariableRecord *pOriginal = &rgOriginalObjectVariableRecords[iIndex];
                const ObjectVariableRecord *pEntry = &rgObjectVariableTable1A5015[iIndex];
                size_t iRecordSize = sizeof(ObjectRecord);
                wchar_t wszProblem[256];

                if (pEntry->strName == nullptr || strcmp(pEntry->strName, pOriginal->strName) != 0)
                {
                    swprintf(wszProblem, sizeof(wszProblem), L"entry %d of the source table names a variable the executable names '%hs'",
                             iIndex, pOriginal->strName);
                    rgstrProblems.push_back(wszProblem);
                    continue;
                }

                for (int iTypeIndex = 0; iTypeIndex < OBJECT_VARIABLE_TYPE_COUNT; ++iTypeIndex)
                {
                    const int bOriginalType = iTypeIndex < (int)strlen(pOriginal->strType)
                                              ? (unsigned char)pOriginal->strType[iTypeIndex] : 0;

                    if ((int)pEntry->rgbType[iTypeIndex] != bOriginalType)
                    {
                        swprintf(wszProblem, sizeof(wszProblem), L"entry %d '%hs' carries its type byte %d as %d, the executable carries %d",
                                 iIndex, pOriginal->strName, iTypeIndex, (int)pEntry->rgbType[iTypeIndex], bOriginalType);
                        rgstrProblems.push_back(wszProblem);
                    }
                }

                if ((int)pEntry->bUnknown09 != (int)pOriginal->bWidth)
                {
                    swprintf(wszProblem, sizeof(wszProblem), L"entry %d '%hs' carries the width byte %d, the executable carries %d",
                             iIndex, pOriginal->strName, (int)pEntry->bUnknown09, (int)pOriginal->bWidth);
                    rgstrProblems.push_back(wszProblem);
                }

                if (pEntry->rgbType[1] != 0 && pEntry->rgbType[0] == OBJECT_VARIABLE_WALK_STEP)
                {
                    iRecordSize = sizeof(AiAnimationRecord);
                }
                else if (pEntry->rgbType[1] != 0 && pEntry->rgbType[0] == OBJECT_VARIABLE_WALK_SIZE_RECORD)
                {
                    iRecordSize = sizeof(ObjectSizeRecord);
                }

                if (pEntry->wOffset < 0 || (size_t)pEntry->wOffset + (size_t)pOriginal->bWidth > iRecordSize)
                {
                    swprintf(wszProblem, sizeof(wszProblem), L"entry %d '%hs' reads %u bytes at offset %d of the %zu byte record its walk stands on",
                             iIndex, pOriginal->strName, (unsigned)pOriginal->bWidth, (int)pEntry->wOffset, iRecordSize);
                    rgstrProblems.push_back(wszProblem);
                }

#if !defined(_WIN64)
                if ((int)pEntry->wOffset != pOriginal->wOffset)
                {
                    swprintf(wszProblem, sizeof(wszProblem), L"entry %d '%hs' counts offset %d, the executable counts %d",
                             iIndex, pOriginal->strName, (int)pEntry->wOffset, pOriginal->wOffset);
                    rgstrProblems.push_back(wszProblem);
                }
#endif
            }

            std::wstring strProblems = L"the object variable table of the source does not walk the record layout of the target: ";
            for (size_t iProblem = 0; iProblem < rgstrProblems.size() && iProblem < 8; ++iProblem)
            {
                strProblems += rgstrProblems[iProblem];
                strProblems += L"; ";
            }
            strProblems += L"(problems: " + std::to_wstring(rgstrProblems.size()) + L")";

            Assert::IsTrue(rgstrProblems.empty(), strProblems.c_str());
        }
    };

    static const int ciSavedLocalWordCount = 3;
    static const int32_t rgdwSavedLocalWords[ciSavedLocalWordCount] = { 0x11111111, 0x22222222, 0x33333333 };

    static const int ciSavedRecordHeaderBytes = 4 + 4 + 4 + 1;

    static const int ciSavedRecordAnimationBytes = 0x24 + 0xC;

    struct StubSavedMapRecord
    {
        RaiMapRecord recRecord;
        char *pvScriptBlock;
        char *pvHookBlock;
    };

    static RaiMapRecord *pvSavedRaiChainForLocalListTests;
    static unsigned short *pwSavedMapGridCellForLocalListTests;
    static int iSavedTempSaveGameLoadedForLocalListTests;

    static void InstallSavedObjectLocalListState(StubSavedMapRecord *precStub)
    {
        memset(&precStub->recRecord, 0, sizeof(precStub->recRecord));
        precStub->pvScriptBlock = (char *)AllocateMemory(16);
        precStub->pvHookBlock = (char *)AllocateMemory(16);
        memset(precStub->pvScriptBlock, 0, 16);
        memset(precStub->pvHookBlock, 0, 16);
        precStub->recRecord.pvScriptBlock = precStub->pvScriptBlock;
        precStub->recRecord.pvHookBlock = precStub->pvHookBlock;

        pvSavedRaiChainForLocalListTests = pvRaiChain1A6406;
        pwSavedMapGridCellForLocalListTests = rgwMapGridCell;
        iSavedTempSaveGameLoadedForLocalListTests = bTempSaveGameLoaded1E05A8;

        pvRaiChain1A6406 = &precStub->recRecord;
        rgwMapGridCell = (unsigned short *)AllocateMemory(MAP_GRID_CELL_ARRAY_SIZE);
        memset(rgwMapGridCell, 0, MAP_GRID_CELL_ARRAY_SIZE);
        bTempSaveGameLoaded1E05A8 = FALSE;
    }

    static void RestoreSavedObjectLocalListState(StubSavedMapRecord *precStub)
    {
        FreeMemory(rgwMapGridCell);
        FreeMemory(precStub->pvScriptBlock);
        FreeMemory(precStub->pvHookBlock);

        pvRaiChain1A6406 = pvSavedRaiChainForLocalListTests;
        rgwMapGridCell = pwSavedMapGridCellForLocalListTests;
        bTempSaveGameLoaded1E05A8 = iSavedTempSaveGameLoadedForLocalListTests;
    }

    static ObjectRecord *BuildSavedObjectLocalListRecord(int iWordCount)
    {
        ObjectRecord *pvObject = (ObjectRecord *)AllocateMemory(sizeof(ObjectRecord));
        memset(pvObject, 0, sizeof(ObjectRecord));
        pvObject->iId = 0;
        pvObject->bActive = 1;
        pvObject->bRuntimeLocalCount = (unsigned char)iWordCount;
        pvObject->pvRuntimeLocalList = (intptr_t *)AllocateMemory(sizeof(intptr_t) * (size_t)iWordCount);

        for (int iWord = 0; iWord < iWordCount; iWord++)
        {
            pvObject->pvRuntimeLocalList[iWord] = rgdwSavedLocalWords[iWord % ciSavedLocalWordCount];
        }

        return pvObject;
    }

    static FILE *WriteSavedObjectLocalListRecord(ObjectRecord *pvObject)
    {
        FILE *file = tmpfile();
        if (file == nullptr)
        {
            return nullptr;
        }

        PutSaveObject(pvObject, file);
        rewind(file);
        return file;
    }

    TEST_CLASS(SaveObjectRuntimeLocalListTests)
    {
    public:
        TEST_METHOD(SaveWritesTheLocalListAsTheFourByteWordsOfTheFile)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            StubSavedMapRecord recStub;
            InstallSavedObjectLocalListState(&recStub);

            ObjectRecord *pvObject = BuildSavedObjectLocalListRecord(ciSavedLocalWordCount);
            ObjectRecord *pvSavedPlayerObjectA = pvPlayerObjectA;
            pvPlayerObjectA = pvObject;
            FILE *file = WriteSavedObjectLocalListRecord(pvObject);
            Assert::IsTrue(file != nullptr, L"the saved object write opened no file to write its record into");

            int32_t rgdwHeader[3];
            SavedObjectRecord recStaging;
            char rgbyAnimation[ciSavedRecordAnimationBytes];
            int32_t rgdwList[ciSavedLocalWordCount];

            Assert::AreEqual((int)sizeof(rgdwHeader), (int)fread(rgdwHeader, 1, sizeof(rgdwHeader), file));
            Assert::AreEqual(0, fgetc(file), L"the saved object write marked a family byte on an object with no family block");
            Assert::AreEqual((int)sizeof(recStaging), (int)fread((char *)&recStaging, 1, sizeof(recStaging), file));
            Assert::AreEqual((int)sizeof(rgbyAnimation), (int)fread(rgbyAnimation, 1, sizeof(rgbyAnimation), file));
            Assert::AreEqual((int)sizeof(rgdwList), (int)fread(rgdwList, 1, sizeof(rgdwList), file));
            Assert::AreEqual(EOF, fgetc(file), L"the saved object record carries bytes past the runtime local list band");

            const int iRecordBytes = ciSavedRecordHeaderBytes + (int)sizeof(SavedObjectRecord)
                + ciSavedRecordAnimationBytes + (int)(sizeof(int32_t) * ciSavedLocalWordCount);

            Assert::AreEqual(783, (int)sizeof(SavedObjectRecord),
                L"the staging record of the saved object record no longer lays out the 783 bytes of the file");
            Assert::AreEqual(iRecordBytes - 4, rgdwHeader[0],
                L"the saved object record measured its own bytes by the pointer width of the live list, not by the 4 byte words of the file");
            Assert::AreEqual(-2, rgdwHeader[1], L"the saved object record did not name the player object it wrote");
            Assert::AreEqual(0, rgdwHeader[2], L"the saved object record wrote a rope id for an object with no gate record");
            Assert::AreEqual(1, recStaging.dwRuntimeLocalList, L"the saved object record did not mark the runtime local list it wrote");
            Assert::AreEqual(ciSavedLocalWordCount, (int)recStaging.bRuntimeLocalCount,
                L"the saved object record lost the runtime local list count of the object");

            for (int iWord = 0; iWord < ciSavedLocalWordCount; iWord++)
            {
                Assert::AreEqual(rgdwSavedLocalWords[iWord], rgdwList[iWord],
                    L"the saved object record wrote a runtime local word out of the width of the live slot it stood in");
            }

            fclose(file);
            FreeMemory(pvObject->pvRuntimeLocalList);
            FreeMemory(pvObject);
            pvPlayerObjectA = pvSavedPlayerObjectA;
            RestoreSavedObjectLocalListState(&recStub);
        }

        TEST_METHOD(SaveReadWidensTheLocalListIntoPointerSizedSlots)
        {
            std::lock_guard<std::mutex> Lock(SharedStateLock);

            StubSavedMapRecord recStub;
            InstallSavedObjectLocalListState(&recStub);

            ObjectRecord *pvObject = BuildSavedObjectLocalListRecord(ciSavedLocalWordCount);
            ObjectRecord *pvSavedPlayerObjectA = pvPlayerObjectA;
            pvPlayerObjectA = pvObject;
            FILE *file = WriteSavedObjectLocalListRecord(pvObject);
            Assert::IsTrue(file != nullptr, L"the saved object write opened no file to write its record into");

            ObjectRecord *pvReadObject = GetSaveObject(file);
            Assert::IsTrue(pvReadObject != nullptr, L"the saved object read answered no record for the record the write made");
            Assert::IsTrue(pvReadObject->pvRuntimeLocalList != nullptr,
                L"the saved object read lost the runtime local list the record marks");
            Assert::AreEqual(ciSavedLocalWordCount, (int)pvReadObject->bRuntimeLocalCount,
                L"the saved object read lost the runtime local list count of the record");

            for (int iWord = 0; iWord < ciSavedLocalWordCount; iWord++)
            {
                Assert::AreEqual(static_cast<intptr_t>(rgdwSavedLocalWords[iWord]), pvReadObject->pvRuntimeLocalList[iWord],
                    L"the saved object read widened a runtime local word into a slot the write cannot name");
            }

            Assert::AreEqual(sizeof(intptr_t) * static_cast<size_t>(ciSavedLocalWordCount),
                GetMemoryBlockSize((void *)pvReadObject->pvRuntimeLocalList),
                L"the saved object read allocated the runtime local list by the 4 byte word of the file, which leaves the pointer sized slots of the live list outside the block it allocates");

            fclose(file);
            FreeMemory(pvReadObject->pvRuntimeLocalList);
            FreeMemory(pvReadObject);
            pvPlayerObjectA = pvSavedPlayerObjectA;
            RestoreSavedObjectLocalListState(&recStub);
        }
    };
}
