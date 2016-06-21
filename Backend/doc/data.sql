-- MySQL dump 10.13  Distrib 5.7.12, for Linux (x86_64)
--
-- Host: localhost    Database: dtf
-- ------------------------------------------------------
-- Server version	5.7.12-0ubuntu1

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Table structure for table `account`
--

DROP TABLE IF EXISTS `account`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `account` (
  `id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `username` varchar(32) NOT NULL,
  `password` varchar(128) NOT NULL,
  `salt` varchar(5) NOT NULL,
  `created` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `last_login` timestamp NULL DEFAULT NULL,
  `first_name` varchar(45) NOT NULL,
  `last_name` varchar(45) NOT NULL,
  `initials` varchar(4) NOT NULL,
  `role` tinyint(3) DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=5 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `account`
--

LOCK TABLES `account` WRITE;
/*!40000 ALTER TABLE `account` DISABLE KEYS */;
INSERT INTO `account` VALUES (2,'marcelgenovese','64245d52c7384994467f0a17f49219fe4bcb666ed2bae8212b62b2233bf2762f480ae7b320116cc83715ae496b89a295e5b1a1bfb4d8cb9023a35c6e92c5993c','=)(Tn','2015-12-22 14:02:42','2016-06-21 19:03:18','Marcel','Genovese','MaGe',1),(3,'anatolisaiz','b35ea662099b75c917acf8b862e71b87f22929f7c1a83bd64dd607cc3a12e7bae941a699755b53dc6415eca78cf4fe20cfc000caf0c64cc4c4aa15676e0d9023','NOTIM','2016-04-16 17:24:38','2016-06-12 11:09:32','Anatoli','Saiz','AnSa',2),(4,'test','26ce655757eb617e4d11a65a81b26b7a4ed50dd3812c6fac7e94b28e16e52735a18bfde1faf251b281155ca230c140e7941f0ea6dc36d1be84b582b5c8ddb5eb','NOTIM','2016-04-17 09:43:32','2016-05-15 05:58:50','test','test','test',2);
/*!40000 ALTER TABLE `account` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `interface`
--

DROP TABLE IF EXISTS `interface`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `interface` (
  `id` int(10) unsigned NOT NULL AUTO_INCREMENT,
  `title` varchar(64) NOT NULL,
  `version` varchar(12) DEFAULT '1.0',
  `code` text,
  `account` int(10) unsigned NOT NULL,
  `created` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `modified` timestamp NULL DEFAULT NULL,
  `visible` tinyint(4) DEFAULT '1',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=16 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `interface`
--

LOCK TABLES `interface` WRITE;
/*!40000 ALTER TABLE `interface` DISABLE KEYS */;
INSERT INTO `interface` VALUES (11,'Test','1000','import QtQuick.Controls 1.5\nimport QtQuick 2.6\nimport QtQuick.Layouts 1.3\nimport DTF 1.0\n\nItem {\n\n	objectName: \"itmRoot\"\n\n	Backend {\n		id: backend\n	}\n\n	GridLayout {\n		columns: 2\n\n	Label {\n		text: qsTr(\"Tet hier!!\")\n		//anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n\n	Button {\n		objectName: \"btnTest\"\n		text: \"Test Button\"\n		onClicked: {\n			backend.signal(objectName, \"default\", lstTest.currentText)\n		}\n	}\n\n	Button {\n		objectName: \"btnStop\"\n		text: \"Stop Script\"\n		onClicked: {\n			backend.signal(objectName)\n		}\n	}\n\n	Button {\n		objectName: \"btnTransform\"\n		text: \"Test Button TR\"\n		onClicked: {\n			text: \"Test Button transformed.\"\n			backend.property(\"txtTest\", \"text\", \"Hallo test\")\n		}\n	}\n\n	TextArea {\n		objectName: \"txtTest\"\n\n		Keys.onReleased: {\n			backend.property(objectName, \"text\", text)\n		}\n	}\n\n	ComboBox {\n		id: lstTest\n		objectName: \"lstTest\"\n\n		width: 200\n		anchors.right: parent.right\n		anchors.left: parent.left\n\n		model: ListModel {\n			ListElement { text: \"Biostat B 2nd - SU/MU Single\" }\n			ListElement { text: \"Biostat B 2nd - SU/MU Twin\" }\n			ListElement { text: \"Biostat B 2nd - RM Single\" }\n			ListElement { text: \"Biostat B 2nd - RM Twin\" }\n			ListElement { text: \"Biostat B 2nd - SU/MU/RM\" }\n		}\n\n		onCurrentIndexChanged: {\n			backend.property(objectName, \"currentIndex\", currentIndex)\n		}\n	}\n\n	}\n}',2,'2016-06-11 19:22:59',NULL,1),(12,'default_not_loaded','1000','import QtQuick.Controls 1.5\nimport QtQuick 2.6\n\nItem {\n	Label {\n		text: qsTr(\"Program not loaded!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:29',NULL,0),(13,'default_not_running','1000','import QtQuick.Controls 1.5\nimport QtQuick 2.6\n\nItem {\n	Label {\n		text: qsTr(\"Program not running!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:39',NULL,0),(14,'default_form_test','1000','import QtQuick.Controls 1.5\nimport QtQuick.Layouts 1.1\nimport QtQuick 2.6\n\nItem {\n	GridLayout {\n		id: grid\n		width: 500\n		height: 300\n		columns: 2\n\n		anchors.centerIn: parent\n\n		Label {\n			text: \"{testTitle}\"\n		}\n	}\n}',2,'2016-06-12 08:55:53',NULL,0),(15,'SelfTest_Willich','1000','import QtQuick 2.5\nimport QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport DTF 1.0\n\nItem {\n\n	Backend {id: backend}\n\n	GridLayout {\n		id: rootLayout\n		columns: 4\n		width: 400\n\n		Label {\n			text: qsTr(\"Self Test - Willich Elektrotechnik GmbH\")\n			Layout.columnSpan: 4\n			font.pixelSize: 18\n			font.weight: bold\n		}\n\n		Item { Layout.columnSpan: 4; height: 10; Layout.fillWidth: true }\n		Label {\n			text: qsTr(\"Analog Inputs:\")\n			Layout.columnSpan: 4\n			font.pixelSize: 16\n			font.weight: bold\n		}\n		Label { text: qsTr(\"1AI1 (0-30V):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI2 (0-30V):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI3 (4-20mA):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI4 (4-20mA):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI5 (4-20mA):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI6 (4-20mA):\") }\n		TextField { readOnly: true; Layout.fillWidth: true }\n\n		Item { Layout.columnSpan: 4; height: 10; Layout.fillWidth: true }\n		Label {\n			text: qsTr(\"Analog Outputs:\")\n			Layout.columnSpan: 4\n			font.pixelSize: 16\n			font.weight: bold\n		}\n		Label { text: qsTr(\"1AO1 (4-20mA):\") }\n		SpinBox { stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2 }\n\n		Label { text: qsTr(\"1AO2 (4-20mA):\") }\n		SpinBox { stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2 }\n\n		Label { text: qsTr(\"1AO3 (4-20mA):\") }\n		SpinBox { stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2 }\n\n		Label { text: qsTr(\"1AO4 (4-20mA):\") }\n		SpinBox { stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2 }\n\n	}\n}',2,'2016-06-21 17:20:41',NULL,1);
/*!40000 ALTER TABLE `interface` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `log`
--

DROP TABLE IF EXISTS `log`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `log` (
  `id` bigint(20) unsigned NOT NULL AUTO_INCREMENT,
  `priority` tinyint(3) unsigned NOT NULL,
  `created` timestamp NULL DEFAULT CURRENT_TIMESTAMP,
  `text` varchar(128) DEFAULT NULL,
  `account` int(10) unsigned DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `log`
--

LOCK TABLES `log` WRITE;
/*!40000 ALTER TABLE `log` DISABLE KEYS */;
/*!40000 ALTER TABLE `log` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `program`
--

DROP TABLE IF EXISTS `program`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `program` (
  `id` int(6) unsigned NOT NULL AUTO_INCREMENT,
  `name` varchar(45) NOT NULL,
  `text` varchar(255) NOT NULL,
  `account` int(10) unsigned NOT NULL,
  `module` tinyint(1) unsigned NOT NULL DEFAULT '0',
  `code` mediumtext NOT NULL,
  `created` timestamp NULL DEFAULT CURRENT_TIMESTAMP,
  `modified` timestamp NULL DEFAULT NULL,
  `version` smallint(4) DEFAULT NULL,
  `autoload` tinyint(1) unsigned DEFAULT '0',
  `current` tinyint(1) unsigned DEFAULT '1',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=10 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `program`
--

LOCK TABLES `program` WRITE;
/*!40000 ALTER TABLE `program` DISABLE KEYS */;
INSERT INTO `program` VALUES (1,'DCU4','DCU4 Controlling over SSH',2,1,'function DCU4(ssh)\n{\n	this.DI = \"/di/\";\n	this.DO = \"/do/\";\n	this.AI = \"/ai/\";\n	this.AO = \"/ao/\";\n\n	this.ssh = ssh;\n	this.dcumancmd = \"/app/bin/dcumancmd \";\n\n	// Generate commandline from parameters\n	this.getCmd = function(type, id, value) {\n		id--;\n		manval = \"manstate\";\n		if(type == this.AO || type == this.AI)\n			manval = \"manval\";\n		cmd =  this.dcumancmd + type + id + \"/mode_multi 131072 && \";\n		cmd += this.dcumancmd + type + id + \"/\" + manval + \" \" + value;\n\n		return cmd;\n	}\n\n	// Test if DCU4 System is available.\n	this.isAvailable = function() {\n		if(this.ssh.exec(\"echo test\")) {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Test if DCU4 System is online (successfully booted up).\n	this.isOnline = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/system/status\");\n		if(result[0] == \"3\" || result[0] == \"2\") {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Read configuration string\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/config_id\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Read firmware string\n	this.getFirmware = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/firmware\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Read configuration author\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/author\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVal = function(type, id, value) {\n		result = this.ssh.exec(this.getCmd(type, id, value));\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVals = function(items) {\n		var cmd = \"\";\n		getCmd = this.getCmd;\n		dcumancmd = this.dcumancmd;\n		AO = this.AO;\n		DI = this.DI;\n		DO = this.DO;\n		AI = this.AI;\n\n		items.forEach(function(item, index, obj) {\n			cmd += getCmd(item.type, item.id, item.value) + \" &&\";\n		}); \n\n		cmd = cmd.substring(0, cmd.length-3);\n\n		result = this.ssh.exec(cmd);\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Get value from In- or Output\n	this.getValue = function(type, id) {\n		id--;\n		result = this.ssh.exec(this.dcumancmd + type + id + \"/value\");\n		if(result[1].length) {\n			return false;\n		}\n\n		return result[0];\n	}\n	\n}','2016-04-15 14:41:24',NULL,55,0,NULL),(2,'Biostat B 2nd','Testing of Biostat B 2nd in all it\'s Variants',3,0,'include(\"standard\");\ninclude(\"dcu4\");\ninclude(\"dtf\");\n\nvar dcu4 = new DCU4(ssh);\n\nios = [\n	{type:dcu4.DO, id:1, value:100.0},\n	{type:dcu4.DO, id:2, value:100.0},\n	{type:dcu4.DO, id:3, value:100.0},\n	{type:dcu4.DO, id:4, value:100.0},\n	{type:dcu4.DO, id:5, value:100.0},\n	{type:dcu4.DO, id:6, value:100.0},\n	{type:dcu4.DO, id:7, value:100.0},\n	{type:dcu4.DO, id:8, value:100.0},\n	{type:dcu4.DO, id:10, value:100.0},\n	{type:dcu4.DO, id:11, value:100.0},\n	{type:dcu4.DO, id:12, value:100.0},\n\n	{type:dcu4.DO, id:17, value:100.0},\n	{type:dcu4.DO, id:18, value:100.0},\n	{type:dcu4.DO, id:19, value:100.0},\n	{type:dcu4.DO, id:20, value:100.0},\n	{type:dcu4.DO, id:21, value:100.0},\n	{type:dcu4.DO, id:22, value:100.0},\n	{type:dcu4.DO, id:23, value:100.0},\n	{type:dcu4.DO, id:24, value:100.0},\n	{type:dcu4.DO, id:26, value:100.0},\n	{type:dcu4.DO, id:27, value:100.0},\n	{type:dcu4.DO, id:28, value:100.0},\n\n	{type:dcu4.AO, id:1, value:5.0},\n	{type:dcu4.AO, id:2, value:6.0},\n	{type:dcu4.AO, id:3, value:7.0},\n	{type:dcu4.AO, id:4, value:8.0},\n	{type:dcu4.AO, id:5, value:9.0},\n	{type:dcu4.AO, id:6, value:10.0},\n	{type:dcu4.AO, id:7, value:11.0},\n	{type:dcu4.AO, id:8, value:12.0},\n	{type:dcu4.AO, id:9, value:6.0},\n	{type:dcu4.AO, id:10, value:7.0},\n	{type:dcu4.AO, id:11, value:8.0},\n	{type:dcu4.AO, id:12, value:9.0},\n	{type:dcu4.AO, id:13, value:10.0},\n	{type:dcu4.AO, id:14, value:11.0},	\n	{type:dcu4.AO, id:15, value:12.0},\n	{type:dcu4.AO, id:16, value:13.0},\n];\n\nwhile(true) {\n	if(dcu4.isOnline()) {\n		print(dcu4.setManVals(ios));\n		sleep(9);\n	} else {\n		print(\"OFFLINE!\");\n	}\n	sleep(1);\n}\n/*\nwhile(true) {\n	if(dcu4.isOnline()) print(dcu4.getConfigId());\nelse print(\"OFFLINE!\");\n	sleep_ms(100);\n}*/\n/*\nwhile(true) {\ntest();\nsleep_ms(10);\n}*/','2016-04-16 17:26:43',NULL,1000,0,NULL),(3,'Development','For development purposes only',3,0,'include(\"standard\");\n\n//while(true) {\n	includeIface(\"Test\");\n	sleep_ms(100);\n//}\nsend(\"txtTest\", \"text\", \"Hello from backend!\");\n\nwhile(true) {\n	value = signalCatch(\"btnTest\");\n	if(value !== false) {\n		print(\"Result: \" + value);\n	}\n\n	value = signalCatch(\"btnStop\");\n	if(value !== false) {\n		break;\n	}\n	sleep_ms(10);\n}','2016-04-16 17:27:14',NULL,1000,0,NULL),(5,'Standard','Standard functions',2,1,'// Sleep function\nfunction sleep_ms( duration ){\n    var now = new Date().getTime();\n    while(new Date().getTime() < now + duration){ /* do nothing */ } \n}\n\n// Sleep function in seconds\nfunction sleep( duration ){\n    var now = new Date().getTime();\n    while(new Date().getTime() < now + duration*1000){ /* do nothing */ } \n}\n','2016-06-01 10:02:56',NULL,0,0,1),(7,'Report','Reporting of tests.',2,1,'function Report(serial, title, description, tpl, prms)\n{\n	// Create report\n	this.id = REPORT.create(serial, title, description, tpl, prms);\n	this.title = title;\n	this.description = description;\n	this.tpl = tpl;\n	this.params = prms;\n\n	// If id is 0 there is an error\n	if(this.id === 0) {\n		return false;\n	}\n\n	// Finish this report. It will be writeprotected by now.\n	this.finish = function() {\n		return REPORT.finish(this.id);\n	}\n\n	// Create new test\n	this.createTest = function(title, description, unit, min, max, expected) {\n		return REPORT.createTest(this.id, title, description, unit, min, max, expected);\n	}\n\n	// Finish test\n	this.finishTest = function(testId, result) {\n		return REPORT.finishTest(testId, result);\n	}\n\n	// Error handling\n	this.lastError = function() {\n		return REPORT.lastError();\n	}\n}','2016-06-03 16:09:57',NULL,0,0,1),(8,'ReportTest','Testing for Report module',2,0,'include(\"report\");\n\nvar test = new Object();\ntest[\'firmware\'] = \"7.23_2323\";\ntest[\'author\'] = \"marcelgenovese\";\n\nreport = new Report(\"00001/16\", \"Biostat B 2nd\", \"Description here\", test);\n//report.finish();','2016-06-12 10:58:43',NULL,1000,0,1),(9,'SelfTest_Willich','',2,0,'include(\"Standard\");\nincludeIface(\"SelfTest_Willich\");\n\nwhile(true) {\n	sleep_ms(100);\n}','2016-06-21 17:29:01',NULL,1000,1,1);
/*!40000 ALTER TABLE `program` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `report`
--

DROP TABLE IF EXISTS `report`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `report` (
  `id` int(6) unsigned NOT NULL AUTO_INCREMENT,
  `title` varchar(45) NOT NULL,
  `description` varchar(255) DEFAULT NULL,
  `created` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `finished` timestamp NULL DEFAULT NULL,
  `account` int(6) unsigned NOT NULL,
  `locked` tinyint(1) unsigned DEFAULT '0',
  `serial` varchar(45) NOT NULL,
  `result` tinyint(1) unsigned NOT NULL DEFAULT '0',
  `template` varchar(64) DEFAULT 'default',
  `params` text,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `report`
--

LOCK TABLES `report` WRITE;
/*!40000 ALTER TABLE `report` DISABLE KEYS */;
/*!40000 ALTER TABLE `report` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `role`
--

DROP TABLE IF EXISTS `role`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `role` (
  `id` tinyint(3) unsigned NOT NULL AUTO_INCREMENT,
  `name` varchar(45) NOT NULL,
  `text` varchar(255) DEFAULT NULL,
  `child` varchar(32) DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=3 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `role`
--

LOCK TABLES `role` WRITE;
/*!40000 ALTER TABLE `role` DISABLE KEYS */;
INSERT INTO `role` VALUES (1,'Admin','Administration group',NULL),(2,'User','Default user group',NULL);
/*!40000 ALTER TABLE `role` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `session`
--

DROP TABLE IF EXISTS `session`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `session` (
  `token` varchar(38) NOT NULL,
  `account` int(10) unsigned DEFAULT NULL,
  `expire` timestamp NULL DEFAULT NULL,
  `master` tinyint(3) unsigned DEFAULT '0',
  `created` timestamp NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`token`),
  UNIQUE KEY `token_UNIQUE` (`token`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `session`
--

LOCK TABLES `session` WRITE;
/*!40000 ALTER TABLE `session` DISABLE KEYS */;
/*!40000 ALTER TABLE `session` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `template`
--

DROP TABLE IF EXISTS `template`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `template` (
  `id` int(6) unsigned NOT NULL AUTO_INCREMENT,
  `name` varchar(32) NOT NULL,
  `code` text NOT NULL,
  `version` varchar(45) NOT NULL,
  `account` varchar(45) NOT NULL,
  `created` timestamp NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `modified` timestamp NULL DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB AUTO_INCREMENT=4 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `template`
--

LOCK TABLES `template` WRITE;
/*!40000 ALTER TABLE `template` DISABLE KEYS */;
INSERT INTO `template` VALUES (3,'default','Type code here ...','1000','2','2016-06-12 12:50:03',NULL);
/*!40000 ALTER TABLE `template` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `test`
--

DROP TABLE IF EXISTS `test`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!40101 SET character_set_client = utf8 */;
CREATE TABLE `test` (
  `id` int(8) unsigned NOT NULL AUTO_INCREMENT,
  `report` int(6) unsigned NOT NULL,
  `title` varchar(48) NOT NULL,
  `description` varchar(128) DEFAULT NULL,
  `unit` varchar(3) DEFAULT NULL,
  `min` float(10,2) DEFAULT NULL,
  `max` float(10,2) DEFAULT NULL,
  `result` float(10,2) DEFAULT NULL,
  `created` timestamp NULL DEFAULT CURRENT_TIMESTAMP,
  `finished` timestamp NULL DEFAULT NULL,
  `expected` float(10,2) DEFAULT NULL,
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `test`
--

LOCK TABLES `test` WRITE;
/*!40000 ALTER TABLE `test` DISABLE KEYS */;
/*!40000 ALTER TABLE `test` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2016-06-21 21:11:09
