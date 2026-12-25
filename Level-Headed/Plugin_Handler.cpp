#include "Plugin_Handler.h"
#include "Common_Strings.h"
#include "../../C_Common_Code/Qt/Readable_Config_File/Readable_Config_File.h"
#include "../Common_Files/Version.h"
#include <QString>
#include <QStringList>
#include <QMap>
#include <QDir>
#include <QTextStream>
#include <QApplication>
#include <QList>
#include <QPair>
#include <QMessageBox>
#include <assert.h>

Plugin_Handler::Plugin_Handler(Main_Window *window, Readable_Config_File *readableConfigFile) {
    assert(window);
    assert(readableConfigFile);
    this->window = window;
    this->readableConfigFile = readableConfigFile;
    this->widget = new QWidget();
}

bool Plugin_Handler::Create_Directories() {
    const QString applicationDirectory = Common_Strings::Application_Data_Directory();
    QDir dir;
    if (applicationDirectory.isEmpty() || !dir.mkpath(applicationDirectory)) {
        this->Show_Read_Write_Error();
        return false;
    }

    const QStringList directories = {
        Common_Strings::STRING_DATA,
        Common_Strings::STRING_LEVELS,
        Common_Strings::STRING_CONFIG,
        Common_Strings::STRING_PLUGINS + "/" + Common_Strings::STRING_GENERATORS,
        Common_Strings::STRING_PLUGINS + "/" + Common_Strings::STRING_INTERPRETERS,
        Common_Strings::STRING_PLUGINS + "/" + Common_Strings::STRING_WRITERS
    };
    for (const QString &directory : directories) {
        if (!dir.mkpath(applicationDirectory + "/" + directory)) {
            this->Show_Read_Write_Error();
            return false;
        }
    }

    #ifdef Q_OS_ANDROID
    const QList<QPair<QString, QString>> bundledPlugins = {
        {QStringLiteral("libSMB1_Compliance_Generator.so"), Common_Strings::STRING_PLUGINS + "/Generators/SMB1_Compliance_Generator.so"},
        {QStringLiteral("libSMB1_Compliance_To_SMB1.so"), Common_Strings::STRING_PLUGINS + "/Interpreters/SMB1_Compliance_To_SMB1.so"},
        {QStringLiteral("libSMB1_Writer.so"), Common_Strings::STRING_PLUGINS + "/Writers/SMB1_Writer.so"},
        {QStringLiteral("libHexagon.so"), Common_Strings::STRING_PLUGINS + "/Hexagon.so"},
        {QStringLiteral("libSequential_Archive.so"), Common_Strings::STRING_PLUGINS + "/Sequential_Archive.so"}
    };
    for (const auto &plugin : bundledPlugins) {
        const QString source = QApplication::applicationDirPath() + "/" + plugin.first;
        const QString destination = applicationDirectory + "/" + plugin.second;
        if (!QFile::exists(source)) {
            QMessageBox::critical(this->widget, Common_Strings::STRING_LEVEL_HEADED,
                                  "The Android package is missing " + plugin.first + ".");
            return false;
        }
        if (QFile::exists(destination) && !QFile::remove(destination)) {
            this->Show_Read_Write_Error();
            return false;
        }
        if (!QFile::copy(source, destination)) {
            this->Show_Read_Write_Error();
            return false;
        }
    }
    #endif

    return true;
}

QStringList Plugin_Handler::Get_Writer_Plugins() {
    //Get all of the available plugins
    QStringList writerList = this->Get_Plugins_From_Folder(Common_Strings::STRING_WRITERS);
    if (writerList.empty()) return QStringList();
    QStringList generatorList = this->Get_Plugins_From_Folder(Common_Strings::STRING_GENERATORS);
    if (generatorList.empty()) return QStringList();
    QStringList interpreterList = this->Get_Plugins_From_Folder(Common_Strings::STRING_INTERPRETERS);
    if (interpreterList.empty()) return QStringList();

    //Get all of the possible Generator and Writer Plugins
    QMap<QString, bool> generators;
    QMap<QString, bool> writers;
    foreach (QString generator, generatorList) {
        generators.insert(generator.split(Common_Strings::STRING_GENERATOR_SPLIT).first(), false);
    }
    foreach (QString writer, writerList) {
        writers.insert(writer.split(Common_Strings::STRING_WRITER_SPLIT).first(), false);
    }

    //Determine which writer plugins are valid
    QStringList validPlugins;
    foreach (QString interpreter, interpreterList) {
        interpreter.chop(interpreter.size()-interpreter.lastIndexOf('.'));
        QStringList names = interpreter.split(Common_Strings::STRING_INTERPRETER_SPLIT);
        QString generator = names.at(0);
        QString writer = names.at(1);
        if (generators.contains(generator) && writers.contains(writer)
            && !writers[writer]) {
            validPlugins.append(writer.replace("_", " "));
            writers[writer] = true; //writer added
        }
    }

    return validPlugins;
}

QStringList Plugin_Handler::Get_Generator_Plugins(const QString &writerPlugin) {
    //Get all of the available plugins
    QStringList generatorList = this->Get_Plugins_From_Folder(Common_Strings::STRING_GENERATORS);
    if (generatorList.empty()) return QStringList();
    QStringList interpreterList = this->Get_Plugins_From_Folder(Common_Strings::STRING_INTERPRETERS);
    if (interpreterList.empty()) return QStringList();

    //Get all of the possible Generator Plugins
    QMap<QString, bool> generators;
    foreach (QString generator, generatorList) {
        generators.insert(generator.split(Common_Strings::STRING_GENERATOR_SPLIT).first(), false);
    }

    //Determine which writer plugins are valid
    QStringList validPlugins;
    foreach (QString interpreter, interpreterList) {
        interpreter.chop(interpreter.size()-interpreter.lastIndexOf('.'));
        QStringList names = interpreter.split(Common_Strings::STRING_INTERPRETER_SPLIT);
        QString generator = names.at(0);
        QString writer = names.at(1);
        if (writerPlugin == writer && generators.contains(generator)
            && !generators[generator]) {
            validPlugins.append(generator.replace("_", " "));
            generators[generator] = true; //generator added
        }
    }

    return validPlugins;
}

QString Plugin_Handler::Get_Interpreter_Name(QString writerPlugin, QString generatorPlugin){
    if (writerPlugin == nullptr || generatorPlugin == nullptr || writerPlugin.isEmpty() || generatorPlugin.isEmpty()) {
        return QString(); //invalid arguments
    }
    return generatorPlugin.replace(" ", "_") + Common_Strings::STRING_INTERPRETER_SPLIT
            + writerPlugin.replace(" ", "_") + Common_Strings::STRING_PLUGIN_EXTENSION;
}

bool Plugin_Handler::Save_Currently_Loaded_Plugins(const QString &writerPlugin, const QString &generatorPlugin) {
    QString settingsFile = Common_Strings::Application_Data_Directory() + "/" + Common_Strings::STRING_CONFIG + "/" + Common_Strings::STRING_LEVEL_HEADED_SETTINGS_FILENAME;
    bool ret1 = this->readableConfigFile->Open(settingsFile);
    if (!ret1) ret1 = this->readableConfigFile->Open_Without_Loading(settingsFile);
    bool ret2 = this->readableConfigFile->Set_Value("Version", Version::VERSION);
    bool ret3 = this->readableConfigFile->Set_Value("Writer_Plugin", writerPlugin);
    bool ret4 = this->readableConfigFile->Set_Value("Generator_Plugin", generatorPlugin);
    bool ret5 = this->readableConfigFile->Save_And_Close();
    return ret1&&ret2&&ret3&&ret4&&ret5;
}

bool Plugin_Handler::Get_Previously_Loaded_Plugins(QString &writerPlugin, QString &generatorPlugin) {
    this->readableConfigFile->Open(Common_Strings::Application_Data_Directory() + "/" + Common_Strings::STRING_CONFIG + "/" + Common_Strings::STRING_LEVEL_HEADED_SETTINGS_FILENAME);
    if (this->readableConfigFile->Get_Value("Writer_Plugin", writerPlugin) &&
        this->readableConfigFile->Get_Value("Generator_Plugin", generatorPlugin)) {
        return true;
    } else {
        writerPlugin = QString();
        generatorPlugin = QString();
        return false;
    }
}

void Plugin_Handler::Show_Read_Write_Error() {
    QMessageBox::critical(this->widget, Common_Strings::STRING_LEVEL_HEADED, Common_Strings::STRING_LEVEL_HEADED +
                         " does not have proper read/write permissions. Cannot continue!",
                          QMessageBox::Ok);
}

QStringList Plugin_Handler::Get_Plugins_From_Folder(const QString &folder) {
    //Only Windows uses .dll files
    QStringList filters;
    filters.append("*" + Common_Strings::STRING_PLUGIN_EXTENSION);

    //Get all of the available plugins in the directory
    QDir dir(Common_Strings::Application_Data_Directory());
    if (!dir.cd(Common_Strings::STRING_PLUGINS) || !dir.cd(folder)) {
        this->Show_Read_Write_Error();
        return QStringList();
    }
    QStringList pluginList = dir.entryList(filters, QDir::Files, QDir::Name);
    if (pluginList.empty()) {
        QString pluginType = folder.toLower().trimmed();
        pluginType.chop(1);
        QMessageBox::critical(this->widget, Common_Strings::STRING_LEVEL_HEADED, Common_Strings::STRING_LEVEL_HEADED
                              + " could not find any " + pluginType + " plugins! Place compatible plugins in the "
                              + folder + " folder.",
                              QMessageBox::Ok);
        return QStringList(); //at least one plugin is necessary
    }
    if (!dir.cdUp()) {
        this->Show_Read_Write_Error();
        return QStringList();
    }
    return pluginList;
}


