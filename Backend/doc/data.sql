-- MySQL dump 10.13  Distrib 5.7.15, for Linux (x86_64)
--
-- Host: localhost    Database: dtf
-- ------------------------------------------------------
-- Server version	5.7.15-0ubuntu0.16.04.1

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
INSERT INTO `account` VALUES (2,'marcelgenovese','64245d52c7384994467f0a17f49219fe4bcb666ed2bae8212b62b2233bf2762f480ae7b320116cc83715ae496b89a295e5b1a1bfb4d8cb9023a35c6e92c5993c','=)(Tn','2015-12-22 14:02:42','2016-10-23 16:31:24','Marcel','Genovese','MaGe',1),(3,'anatolisaiz','b35ea662099b75c917acf8b862e71b87f22929f7c1a83bd64dd607cc3a12e7bae941a699755b53dc6415eca78cf4fe20cfc000caf0c64cc4c4aa15676e0d9023','NOTIM','2016-04-16 17:24:38','2016-10-23 09:53:24','Anatoli','Saiz','AnSa',2),(4,'test','26ce655757eb617e4d11a65a81b26b7a4ed50dd3812c6fac7e94b28e16e52735a18bfde1faf251b281155ca230c140e7941f0ea6dc36d1be84b582b5c8ddb5eb','NOTIM','2016-04-17 09:43:32','2016-05-15 05:58:50','test','test','test',2);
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
) ENGINE=InnoDB AUTO_INCREMENT=24 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `interface`
--

LOCK TABLES `interface` WRITE;
/*!40000 ALTER TABLE `interface` DISABLE KEYS */;
INSERT INTO `interface` VALUES (12,'default_not_loaded','1000','import QtQuick.Controls 1.4\nimport QtQuick 2.5\n\nItem {\n	Label {\n		text: qsTr(\"Program not loaded!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:29',NULL,0),(13,'default_not_running','1000','import QtQuick.Controls 1.4\nimport QtQuick 2.5\n\nItem {\n	Label {\n		text: qsTr(\"Program not running!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:39',NULL,0),(14,'default_form_test','1000','import QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport QtQuick 2.5\n\nItem {\n	GridLayout {\n		id: grid\n		width: 500\n		height: 300\n		columns: 2\n\n		anchors.centerIn: parent\n\n		Label {\n			text: \"{testTitle}\"\n		}\n	}\n}',2,'2016-06-12 08:55:53',NULL,0),(15,'SelfTest_Willich','1000','import QtQuick 2.5\nimport QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport DTF 1.0\n\nItem {\n\n	Backend {id: backend}\n\n	GridLayout {\n		id: rootLayout\n		columns: 4\n		width: 400\n\n		Label {\n			text: qsTr(\"Self Test - Willich Elektrotechnik GmbH\")\n			Layout.columnSpan: 4\n			font.pixelSize: 18\n		}\n\n		Button { objectName: \"btnInputs\"; text: \"Display Inputs\"; onClicked: { backend.signal(objectName) } }\n		Button { objectName: \"btnOutputs\"; text: \"Display Outputs\"; onClicked: { backend.signal(objectName) } }\n\n	}\n}',2,'2016-06-21 17:20:41',NULL,1),(16,'SelfTest_Willich_Outputs','1000','import QtQuick 2.5\nimport QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport DTF 1.0\n\nItem {\n\n	Backend {id: backend}\n\n	GridLayout {\n		id: rootLayout\n		columns: 4\n		width: 400\n\n		Label {\n			text: qsTr(\"Self Test - Outputs\")\n			Layout.columnSpan: 4\n			font.pixelSize: 18\n		}\n\n		Item { Layout.columnSpan: 4; height: 10; Layout.fillWidth: true }\n		Label {\n			text: qsTr(\"Analog Outputs:\")\n			Layout.columnSpan: 3\n			font.pixelSize: 16\n		}\n		Button { objectName: \"btnBack\"; text: \"Back\"; Layout.fillWidth: true; onClicked: { backend.signal(objectName) } }\n\n		Label { text: qsTr(\"1AO1 (4-20mA):\") }\n		SpinBox { objectName: \"spn1AO1\"; stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2; onValueChanged: { backend.property(objectName, \"value\", value) } }\n\n		Label { text: qsTr(\"1AO2 (4-20mA):\") }\n		SpinBox { objectName: \"spn1AO2\"; stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2; onValueChanged: { backend.property(objectName, \"value\", value) } }\n\n		Label { text: qsTr(\"1AO3 (4-20mA):\") }\n		SpinBox { objectName: \"spn1AO3\"; stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2; onValueChanged: { backend.property(objectName, \"value\", value) } }\n\n		Label { text: qsTr(\"1AO4 (4-20mA):\") }\n		SpinBox { objectName: \"spn1AO4\"; stepSize: 0.25; value: 04.00; minimumValue: 04.00; maximumValue: 20.00; decimals: 2; onValueChanged: { backend.property(objectName, \"value\", value) } }\n\n		Label {\n			text: qsTr(\"Foam/Level 1:\")\n			Layout.columnSpan: 4\n			font.pixelSize: 16\n		}\n		ExclusiveGroup { id: foamLevel1 }\n		RadioButton { text: \"Low\"; checked: true; exclusiveGroup: foamLevel1; Layout.columnSpan: 2 }\n		RadioButton { text: \"High\"; exclusiveGroup: foamLevel1; Layout.columnSpan: 2 }\n	}\n}',2,'2016-06-22 17:38:23',NULL,1),(18,'SelfTest_Willich_Inputs','1000','import QtQuick 2.5\nimport QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport DTF 1.0\n\nItem {\n\n	Backend {id: backend}\n\n	GridLayout {\n		id: rootLayout\n		columns: 4\n		width: 400\n\n		Label {\n			text: qsTr(\"Self Test - Inputs\")\n			Layout.columnSpan: 4\n			font.pixelSize: 18\n		}\n\n		Item { Layout.columnSpan: 4; height: 10; Layout.fillWidth: true }\n		Label {\n			text: qsTr(\"Analog Inputs:\")\n			Layout.columnSpan: 3\n			font.pixelSize: 16\n		}\n		Button { objectName: \"btnBack\"; text: \"Back\"; Layout.fillWidth: true; onClicked: { backend.signal(objectName) } }\n\n		Label { text: qsTr(\"1AI1 (0-30V):\") }\n		TextField { objectName: \"txt1AI1\"; readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI2 (0-30V):\") }\n		TextField { objectName: \"txt1AI2\"; readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI3 (4-20mA):\") }\n		TextField { objectName: \"txt1AI3\"; readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI4 (4-20mA):\") }\n		TextField { objectName: \"txt1AI4\"; readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI5 (4-20mA):\") }\n		TextField { objectName: \"txt1AI5\"; readOnly: true; Layout.fillWidth: true }\n		Label { text: qsTr(\"1AI6 (4-20mA):\") }\n		TextField { objectName: \"txt1AI6\"; readOnly: true; Layout.fillWidth: true }\n\n		Label {\n			text: qsTr(\"Active Relais:\")\n			Layout.columnSpan: 4\n			font.pixelSize: 16\n		}\n\n		Label { text: qsTr(\"Select: \") }\n		SpinBox { objectName: \"spnAIfirst\"; stepSize: 1; value: 2; minimumValue: 2; maximumValue: 5; decimals: 0; onValueChanged: { backend.property(objectName, \"value\", value) } }\n		Label { text: qsTr(\"AI\") }\n		SpinBox { objectName: \"spnAIsecond\"; stepSize: 1; value: 1; minimumValue: 1; maximumValue: 28; decimals: 0; onValueChanged: { backend.property(objectName, \"value\", value) } }\n	}\n}',2,'2016-06-22 17:39:37',NULL,1),(20,'Development','1000','import QtQuick 2.3\nimport QtQuick.Controls 1.2\nimport QtQuick.Layouts 1.3\nRectangle {\n	id: rootObj\n    width: 100; height: 100\n    gradient: Gradient {\n        GradientStop { position: 0.0; color: \"#353535\" }\n        GradientStop { position: 0.35; color: \"#555555\" }\n        GradientStop { position: 1.0; color: \"#353535\" }\n    }\n\n	Rectangle {\n		id: contentObj\n        anchors.centerIn: parent\n\n		color: \"#353535\"\n		border.width: 1\n		border.color: \"#666\"\n		width: rootObj.width * 0.75\n		height: width / 16 * 9\n\n		Rectangle {\n			id: bottomObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.bottom: parent.bottom\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.bottomMargin: 1\n		}\n\n		Rectangle {\n			id: centerObj\n			anchors.left: topObj.left\n			anchors.right: topObj.right\n			anchors.top: topObj.bottom\n			anchors.bottom: bottomObj.top\n			color: \"#353535\"\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n		}\n\n		Rectangle {\n			id: topObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.top: parent.top\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.topMargin: 1\n\n			Label {\n				id: title\n				text: \"Dialog Title\"\n				font.pixelSize: rootObj.width / 40\n				anchors.fill: parent\n				anchors.margins: rootObj.width / 100\n			}\n		}\n    }\n}',2,'2016-09-23 12:21:03',NULL,1),(21,'Dialog_Skeleton','1000','import QtQuick 2.3\nimport QtQuick.Controls 1.2\nimport QtQuick.Layouts 1.3\nRectangle {\n	id: rootObj\n    width: 100; height: 100\n    gradient: Gradient {\n        GradientStop { position: 0.0; color: \"#353535\" }\n        GradientStop { position: 0.35; color: \"#555555\" }\n        GradientStop { position: 1.0; color: \"#353535\" }\n    }\n\n	Rectangle {\n		id: contentObj\n        anchors.centerIn: parent\n\n		color: \"#353535\"\n		border.width: 1\n		border.color: \"#666\"\n		width: rootObj.width * 0.75\n		height: width / 16 * 9\n\n		Rectangle {\n			id: bottomObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.bottom: parent.bottom\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.bottomMargin: 1\n		}\n\n		Rectangle {\n			id: centerObj\n			anchors.left: topObj.left\n			anchors.right: topObj.right\n			anchors.top: topObj.bottom\n			anchors.bottom: bottomObj.top\n			color: \"#353535\"\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n		}\n\n		Rectangle {\n			id: topObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.top: parent.top\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.topMargin: 1\n\n			Label {\n				id: title\n				text: \"Dialog Title\"\n				font.pixelSize: rootObj.width / 40\n				anchors.fill: parent\n				anchors.margins: rootObj.width / 100\n			}\n		}\n    }\n}',2,'2016-10-22 16:12:22',NULL,1),(22,'DCU4_Start','1000','import QtQuick 2.3\nimport QtQuick.Controls 1.2\nimport QtQuick.Controls.Styles 1.2\nimport QtQuick.Layouts 1.3\nimport DTF 1.0\n\nRectangle {\n	\n	Backend {id: backend}\n\n	id: rootObj\n    width: 100; height: 100\n    gradient: Gradient {\n        GradientStop { position: 0.0; color: \"#353535\" }\n        GradientStop { position: 0.35; color: \"#555555\" }\n        GradientStop { position: 1.0; color: \"#353535\" }\n    }\n\n	Rectangle {\n		id: contentObj\n        anchors.centerIn: parent\n\n		color: \"#353535\"\n		border.width: 1\n		border.color: \"#666\"\n		width: rootObj.width * 0.75\n		height: width / 16 * 9\n\n		Rectangle {\n			id: bottomObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.bottom: parent.bottom\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.bottomMargin: 1\n\n			Button {\n				objectName: \"btnRun\"\n				enabled: false\n				text: \"Run Test\"\n				anchors.right: parent.right\n				anchors.verticalCenter: parent.verticalCenter\n				anchors.rightMargin: 10\n				width: rootObj.width * 0.13\n				height: rootObj.width * 0.030\n				onClicked: { backend.signal(objectName) }\n			}\n		}\n\n		Rectangle {\n			id: centerObj\n			anchors.left: topObj.left\n			anchors.right: topObj.right\n			anchors.top: topObj.bottom\n			anchors.bottom: bottomObj.top\n			color: \"#353535\"\n			anchors.margins: rootObj.width * 0.03\n\n			GridLayout {	\n				id: layout1\n				columns: 2\n\n				Label { text: \"Device available:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblSsh\"; text: \"Offline\"; font.pixelSize: rootObj.width / 80; color: \"red\" }\n\n				Label { text: \"Device status:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblStatus\"; text: \"Offline\"; font.pixelSize: rootObj.width / 80; color: \"red\" }\n\n				Label { text: \"Configuration ID:     \"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblConfig\"; text: \"B_D456_C\"; font.pixelSize: rootObj.width / 80 }\n\n				Label { text: \"Firmware:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblFirmware\"; text: \"7.11\"; font.pixelSize: rootObj.width / 80 }\n\n				Label { text: \"Author:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblAuthor\"; text: \"Hans Peter\"; font.pixelSize: rootObj.width / 80 }\n\n				Label { text: \"Adapter:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblAdapter\"; text: \"Biostat B 2nd\"; font.pixelSize: rootObj.width / 80 }\n\n				Label { text: \"Mains:\"; font.pixelSize: rootObj.width / 80 }\n				Label { objectName: \"lblMains\"; text: \"Not connected\"; font.pixelSize: rootObj.width / 80 }\n			}\n\n			Rectangle {\n				color: \"#353535\"\n				anchors.left: parent.left\n				anchors.right: parent.right\n				anchors.bottom: parent.bottom\n				anchors.top: layout1.bottom\n\n				ColumnLayout {\n					anchors.centerIn: parent\n					Label { text: \"Detected device:\"; font.pixelSize: rootObj.width / 80 }\n					Label { objectName: \"lblDevice\"; text: \"Biostat B 2nd SU/MU Single\"; font.pixelSize: rootObj.width / 30 }\n				}\n			}\n		}\n\n		Rectangle {\n			id: topObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.top: parent.top\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.topMargin: 1\n\n			Label {\n				objectName: \"lblTitle\"\n				text: \"Dialog Title\"\n				font.pixelSize: rootObj.width / 40\n				anchors.fill: parent\n				anchors.margins: rootObj.width / 100\n			}\n		}\n    }\n}',2,'2016-10-22 16:13:27',NULL,1),(23,'DCU4_Test','1000','import QtQuick 2.3\nimport QtQuick.Controls 1.2\nimport QtQuick.Controls.Styles 1.2\nimport QtQuick.Layouts 1.3\nimport DTF 1.0\n\nRectangle {\n	\n	Backend {id: backend}\n\n	id: rootObj\n    width: 100; height: 100\n    gradient: Gradient {\n        GradientStop { position: 0.0; color: \"#353535\" }\n        GradientStop { position: 0.35; color: \"#555555\" }\n        GradientStop { position: 1.0; color: \"#353535\" }\n    }\n\n	Rectangle {\n		id: contentObj\n        anchors.centerIn: parent\n\n		color: \"#353535\"\n		border.width: 1\n		border.color: \"#666\"\n		width: rootObj.width * 0.75\n		height: width / 16 * 9\n\n		Rectangle {\n			id: bottomObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.bottom: parent.bottom\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.bottomMargin: 1\n\n			Button {\n				id: btnRetest\n				objectName: \"btnRetest\"\n				enabled: false\n				text: \"Retest\"\n				anchors.right: parent.right\n				anchors.verticalCenter: parent.verticalCenter\n				anchors.rightMargin: 10\n				width: rootObj.width * 0.13\n				height: rootObj.width * 0.030\n				onClicked: { backend.signal(objectName) }\n			}\n\n			Button {\n				objectName: \"btnStop\"\n				enabled: false\n				text: \"Stop\"\n				anchors.right: btnRetest.left\n				anchors.verticalCenter: parent.verticalCenter\n				anchors.rightMargin: 10\n				width: rootObj.width * 0.13\n				height: rootObj.width * 0.030\n				onClicked: { backend.signal(objectName) }\n			}\n		}\n\n		Rectangle {\n			id: centerObj\n			anchors.left: topObj.left\n			anchors.right: topObj.right\n			anchors.top: topObj.bottom\n			anchors.bottom: bottomObj.top\n			color: \"#353535\"\n			anchors.margins: rootObj.width * 0.03\n\n			Label {\n				id: lblDesc\n				text: \"Test description:\"\n				font.pixelSize: rootObj.width / 80	\n			}\n\n			TextArea {\n				anchors.top: lblDesc.bottom;\n				anchors.left: parent.left;\n				anchors.right: parent.right;\n				readOnly: true\n				text: \"Test description here...\"\n				font.pixelSize: rootObj.width / 100\n				height: rootObj.width / 10\n				anchors.topMargin: 5\n			}\n		}\n\n		Rectangle {\n			id: topObj\n			color: \"#3F3F3F\"\n			height: parent.height * 0.11\n			anchors.left: parent.left\n			anchors.right: parent.right\n			anchors.top: parent.top\n			anchors.leftMargin: 1\n			anchors.rightMargin: 1\n			anchors.topMargin: 1\n\n			Label {\n				objectName: \"lblTitle\"\n				text: \"Dialog Title\"\n				font.pixelSize: rootObj.width / 40\n				anchors.fill: parent\n				anchors.margins: rootObj.width / 100\n			}\n		}\n    }\n}',2,'2016-10-23 16:15:28',NULL,1);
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
) ENGINE=InnoDB AUTO_INCREMENT=70 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `log`
--

LOCK TABLES `log` WRITE;
/*!40000 ALTER TABLE `log` DISABLE KEYS */;
INSERT INTO `log` VALUES (1,1,'2016-10-23 16:31:04','[USER] Log cleared ',2),(2,0,'2016-10-23 16:31:04','[IFACE] Frontend processBinaryMessage() called',0),(3,0,'2016-10-23 16:31:04','[IFACE] Frontend processBinaryMessage() called',0),(4,0,'2016-10-23 16:31:05','[IFACE] Frontend processBinaryMessage() called',0),(5,0,'2016-10-23 16:31:05','[IFACE] PING send',0),(6,0,'2016-10-23 16:31:05','[IFACE] PONG received',0),(7,0,'2016-10-23 16:31:08','[IFACE] Frontend processBinaryMessage() called',0),(8,0,'2016-10-23 16:31:09','[IFACE] Frontend processBinaryMessage() called',0),(9,0,'2016-10-23 16:31:09','[IFACE] Frontend processBinaryMessage() called',0),(10,0,'2016-10-23 16:31:09','[IFACE] Frontend processBinaryMessage() called',0),(11,0,'2016-10-23 16:31:09','[IFACE] Frontend processBinaryMessage() called',0),(12,0,'2016-10-23 16:31:10','[IFACE] Frontend processBinaryMessage() called',0),(13,0,'2016-10-23 16:31:10','[IFACE] Frontend processBinaryMessage() called',0),(14,0,'2016-10-23 16:31:10','[IFACE] Frontend processBinaryMessage() called',0),(15,0,'2016-10-23 16:31:10','[IFACE] PING send',0),(16,0,'2016-10-23 16:31:10','[IFACE] PONG received',0),(17,0,'2016-10-23 16:31:10','[IFACE] Frontend processBinaryMessage() called',0),(18,0,'2016-10-23 16:31:11','[IFACE] Frontend processBinaryMessage() called',0),(19,0,'2016-10-23 16:31:11','[IFACE] Frontend processBinaryMessage() called',0),(20,0,'2016-10-23 16:31:15','[IFACE] PING send',0),(21,0,'2016-10-23 16:31:15','[IFACE] PONG received',0),(22,0,'2016-10-23 16:31:19','[IFACE] Frontend processBinaryMessage() called',0),(23,1,'2016-10-23 16:31:19','[IFACE] Logout  [127.0.0.1]',2),(24,1,'2016-10-23 16:31:19','[IFACE] Logout  [127.0.0.1]',0),(25,1,'2016-10-23 16:31:19','[IFACE] Frontend disconnected [127.0.0.1]',0),(26,0,'2016-10-23 16:31:20','[IFACE] PING send',0),(27,1,'2016-10-23 16:31:23','[IFACE] New Frontend connection [127.0.0.1]',0),(28,0,'2016-10-23 16:31:23','[IFACE] Frontend processBinaryMessage() called',0),(29,0,'2016-10-23 16:31:24','[IFACE] Frontend processBinaryMessage() called',0),(30,1,'2016-10-23 16:31:24','[IFACE] Master login [127.0.0.1]',2),(31,0,'2016-10-23 16:31:25','[IFACE] PING send',0),(32,0,'2016-10-23 16:31:25','[IFACE] PONG received',0),(33,0,'2016-10-23 16:31:26','[IFACE] Frontend processBinaryMessage() called',0),(34,1,'2016-10-23 16:31:26','[USER] Program start requested  (Development)',2),(35,0,'2016-10-23 16:31:29','[IFACE] Frontend processBinaryMessage() called',0),(36,1,'2016-10-23 16:31:29','[USER] Program stop requested  (Development)',2),(37,0,'2016-10-23 16:31:30','[IFACE] PING send',0),(38,0,'2016-10-23 16:31:30','[IFACE] PONG received',0),(39,0,'2016-10-23 16:31:33','[IFACE] Frontend processBinaryMessage() called',0),(40,0,'2016-10-23 16:31:34','[IFACE] Frontend processBinaryMessage() called',0),(41,0,'2016-10-23 16:31:35','[IFACE] Frontend processBinaryMessage() called',0),(42,0,'2016-10-23 16:31:35','[IFACE] PING send',0),(43,0,'2016-10-23 16:31:35','[IFACE] PONG received',0),(44,0,'2016-10-23 16:31:36','[IFACE] Frontend processBinaryMessage() called',0),(45,0,'2016-10-23 16:31:36','[IFACE] Frontend processBinaryMessage() called',0),(46,1,'2016-10-23 16:31:36','[USER] Program saved Willich_Test',2),(47,0,'2016-10-23 16:31:37','[IFACE] Frontend processBinaryMessage() called',0),(48,0,'2016-10-23 16:31:40','[IFACE] Frontend processBinaryMessage() called',0),(49,1,'2016-10-23 16:31:40','[IFACE] Logout  [127.0.0.1]',2),(50,1,'2016-10-23 16:31:40','[IFACE] Logout  [127.0.0.1]',0),(51,1,'2016-10-23 16:31:40','[IFACE] Frontend disconnected [127.0.0.1]',0),(52,0,'2016-10-23 16:31:40','[IFACE] PING send',0),(53,0,'2016-10-23 16:31:45','[IFACE] PING send',0),(54,0,'2016-10-23 16:31:50','[IFACE] PING send',0),(55,0,'2016-10-23 16:31:55','[IFACE] PING send',0),(56,0,'2016-10-23 16:32:00','[IFACE] PING send',0),(57,0,'2016-10-23 16:32:05','[IFACE] PING send',0),(58,0,'2016-10-23 16:32:10','[IFACE] PING send',0),(59,0,'2016-10-23 16:32:15','[IFACE] PING send',0),(60,0,'2016-10-23 16:32:20','[IFACE] PING send',0),(61,0,'2016-10-23 16:32:25','[IFACE] PING send',0),(62,0,'2016-10-23 16:32:30','[IFACE] PING send',0),(63,0,'2016-10-23 16:32:35','[IFACE] PING send',0),(64,0,'2016-10-23 16:32:40','[IFACE] PING send',0),(65,0,'2016-10-23 16:32:45','[IFACE] PING send',0),(66,0,'2016-10-23 16:32:50','[IFACE] PING send',0),(67,0,'2016-10-23 16:32:55','[IFACE] PING send',0),(68,0,'2016-10-23 16:33:00','[IFACE] PING send',0),(69,0,'2016-10-23 16:33:05','[IFACE] PING send',0);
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
) ENGINE=InnoDB AUTO_INCREMENT=23 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `program`
--

LOCK TABLES `program` WRITE;
/*!40000 ALTER TABLE `program` DISABLE KEYS */;
INSERT INTO `program` VALUES (1,'DCU4','DCU4 Controlling over SSH',2,1,'function DCU4(ssh)\n{\n	this.DI = \"/di/\";\n	this.DO = \"/do/\";\n	this.AI = \"/ai/\";\n	this.AO = \"/ao/\";\n\n	this.ssh = ssh;\n	this.dcumancmd = \"/app/bin/dcumancmd \";\n\n	// Generate commandline from parameters\n	this.getCmd = function(type, id, value) {\n		id--;\n		manval = \"manstate\";\n		if(type == this.AO || type == this.AI)\n			manval = \"manval\";\n		cmd =  this.dcumancmd + type + id + \"/mode_multi 131072 && \";\n		cmd += this.dcumancmd + type + id + \"/\" + manval + \" \" + value;\n\n		return cmd;\n	}\n\n	// Test if DCU4 System is available.\n	this.isAvailable = function() {\n		if(this.ssh.exec(\"echo test\")) {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Test if DCU4 System is online (successfully booted up).\n	this.isOnline = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/system/status\");\n		if(result === false) return false;\n		if(result[0] == \"3\" || result[0] == \"2\") {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Read configuration string\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/config_id\");\n\n		if(result === false || result[1].length) return false;\n		return result[0];\n	}\n\n	// Read firmware string\n	this.getFirmware = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/firmware\");\n\n		if(result === false || result[1].length) return false;\n		return result[0];\n	}\n\n	// Read configuration author\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/author\");\n\n		if(result === false || result[1].length) return false;\n		return result[0];\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVal = function(type, id, value) {\n		result = this.ssh.exec(this.getCmd(type, id, value));\n\n		if(result === false)\n			return false;\n\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVals = function(items) {\n		var cmd = \"\";\n		getCmd = this.getCmd;\n		dcumancmd = this.dcumancmd;\n		AO = this.AO;\n		DI = this.DI;\n		DO = this.DO;\n		AI = this.AI;\n\n		items.forEach(function(item, index, obj) {\n			cmd += getCmd(item.type, item.id, item.value) + \" &&\";\n		}); \n\n		cmd = cmd.substring(0, cmd.length-3);\n\n		result = this.ssh.exec(cmd);\n\n		if(result === false)\n			return false;\n\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Get value from In- or Output\n	this.getValue = function(type, id) {\n		id--;\n		result = this.ssh.exec(this.dcumancmd + type + id + \"/value\");\n		if(result === false)\n			return false;\n\n		if(result[1].length) {\n			return false;\n		}\n\n		return result[0];\n	}\n	\n}','2016-04-15 14:41:24',NULL,55,0,NULL),(2,'Biostat B 2nd','Testing of Biostat B 2nd in all it\'s Variants',3,0,'include(\"standard\");\ninclude(\"dcu4\");\n\nvar dcu4 = new DCU4(ssh);\n\nios = [\n	{type:dcu4.DO, id:1, value:100.0},\n	{type:dcu4.DO, id:2, value:100.0},\n	{type:dcu4.DO, id:3, value:100.0},\n	{type:dcu4.DO, id:4, value:100.0},\n	{type:dcu4.DO, id:5, value:100.0},\n	{type:dcu4.DO, id:6, value:100.0},\n	{type:dcu4.DO, id:7, value:100.0},\n	{type:dcu4.DO, id:8, value:100.0},\n	{type:dcu4.DO, id:10, value:100.0},\n	{type:dcu4.DO, id:11, value:100.0},\n	{type:dcu4.DO, id:12, value:100.0},\n\n	{type:dcu4.DO, id:17, value:100.0},\n	{type:dcu4.DO, id:18, value:100.0},\n	{type:dcu4.DO, id:19, value:100.0},\n	{type:dcu4.DO, id:20, value:100.0},\n	{type:dcu4.DO, id:21, value:100.0},\n	{type:dcu4.DO, id:22, value:100.0},\n	{type:dcu4.DO, id:23, value:100.0},\n	{type:dcu4.DO, id:24, value:100.0},\n	{type:dcu4.DO, id:26, value:100.0},\n	{type:dcu4.DO, id:27, value:100.0},\n	{type:dcu4.DO, id:28, value:100.0},\n\n	{type:dcu4.AO, id:1, value:5.0},\n	{type:dcu4.AO, id:2, value:6.0},\n	{type:dcu4.AO, id:3, value:7.0},\n	{type:dcu4.AO, id:4, value:8.0},\n	{type:dcu4.AO, id:5, value:9.0},\n	{type:dcu4.AO, id:6, value:10.0},\n	{type:dcu4.AO, id:7, value:11.0},\n	{type:dcu4.AO, id:8, value:12.0},\n	{type:dcu4.AO, id:9, value:6.0},\n	{type:dcu4.AO, id:10, value:7.0},\n	{type:dcu4.AO, id:11, value:8.0},\n	{type:dcu4.AO, id:12, value:9.0},\n	{type:dcu4.AO, id:13, value:10.0},\n	{type:dcu4.AO, id:14, value:11.0},	\n	{type:dcu4.AO, id:15, value:12.0},\n	{type:dcu4.AO, id:16, value:13.0},\n];\n\nwhile(true) {\n	if(dcu4.isOnline()) {\n		print(dcu4.setManVals(ios));\n		sleep(2);\n	} else {\n		print(\"OFFLINE!\");\n	}\n	sleep(1);\n}\n/*\nwhile(true) {\n	if(dcu4.isOnline()) print(dcu4.getConfigId());\nelse print(\"OFFLINE!\");\n	sleep_ms(100);\n}*/\n/*\nwhile(true) {\ntest();\nsleep_ms(10);\n}*/','2016-04-16 17:26:43',NULL,1000,0,NULL),(3,'Development','For development purposes only',3,0,'include(\"Standard\");\ninclude(\"DCU4\");\ninclude(\"DCU4_Start\");\n\nwhile(true) {\n	includeIface(\"DCU4_Test\");\n	sleep(1);\n}','2016-04-16 17:27:14',NULL,1000,0,NULL),(5,'Standard','Standard functions',2,1,'// Sleep function\nfunction sleep_ms( duration ){\n    scriptSleepMs(duration);\n}\n\n// Sleep function in seconds\nfunction sleep( duration ){\n    scriptSleep(duration);\n}\n','2016-06-01 10:02:56',NULL,0,0,1),(7,'Report','Reporting of tests.',2,1,'function Report(serial, title, description)\n{\n	// Create report\n	this.id = REPORT.create(serial, title, description);\n	this.title = title;\n	this.description = description;\n\n	// If id is 0 there is an error\n	if(this.id === 0) {\n		return false;\n	}\n\n	// Finish this report. It will be writeprotected by now.\n	this.finish = function() {\n		return REPORT.finish(this.id);\n	}\n\n	// Create new test\n	this.createTest = function(title, description, unit, min, max, expected) {\n		return REPORT.createTest(this.id, title, description, unit, min, max, expected);\n	}\n\n	// Finish test\n	this.finishTest = function(testId, result) {\n		return REPORT.finishTest(testId, result);\n	}\n\n	// Error handling\n	this.lastError = function() {\n		return REPORT.lastError();\n	}\n}','2016-06-03 16:09:57',NULL,0,0,1),(8,'RelaisSwitch','Functions for working with relais switch PCB.',2,1,'include(\"Standard\");\n\nfunction RelaisSwitch(mbDevice,\n	addr1DI, addr2DI, addr3DI, addr4DI, addr5DI, addr6DI)\n{\n	this.device = mbDevice;\n\n	this.addr1  = addr1DI;\n	this.addr2  = addr2DI;\n	this.addr3  = addr3DI;\n	this.addr4  = addr4DI;\n	this.addr5  = addr5DI;\n	this.addr6  = addr6DI;\n\n	/*this.findBitPosByNum = function(bitNum) {\n		result = -1;\n		curNum = 0;\n		for(i=0; i<16; i++) {\n			if(this.mask & (1 << i)) {\n				curNum++;\n				result = i;\n\n				if(curNum == bitNum) break;\n			}\n		}\n\n		return result;\n	}*/\n\n	this.select = function(addr) {\n		this.unselect();\n		sleep_ms(2); // Sleep to guarantee a disconnected relais\n		addr = addr - 1;\n		result  = !this.device.forceSingleCoil(addr1DI, (addr & 1));\n		result += !this.device.forceSingleCoil(addr2DI, (addr & 2));\n		result += !this.device.forceSingleCoil(addr3DI, (addr & 4));\n		result += !this.device.forceSingleCoil(addr4DI, (addr & 8));\n		result += !this.device.forceSingleCoil(addr5DI, (addr & 16));\n\n		result += !this.device.forceSingleCoil(addr6DI, !(addr & 16));\n\n		return (result == 0) ? true : false;\n	}\n\n	this.unselect = function() {\n		result =  !this.device.forceSingleCoil(addr5DI, 1);\n		result += !this.device.forceSingleCoil(addr6DI, 1);\n\n		return (result == 0) ? true : false;\n	}\n\n	//this.unselect(); // Disabled because of timeout on first start if device is unavailable\n}','2016-06-11 07:24:37',NULL,0,0,1),(10,'Wago_750_483','Measure voltages from 0 to 30V',2,1,'function Wago_750_483(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0018312782322061;\n\n	this.channel1 = function() {\n		value = this.device.readInputRegisters(this.addr, 1);\n		return (value === false) ? false : value[0] * this.res;\n	}\n\n	this.channel2 = function() {\n		value = this.device.readInputRegisters(this.addr+1, 1);\n		return (value === false) ? false : value[0] * this.res;\n	}\n}','2016-06-11 09:08:40',NULL,0,0,1),(12,'WillichTestingDevice','Willich Elektrotechnik Testing device.',2,1,'include(\"Wago_750_483\");\ninclude(\"Wago_753_455\");\ninclude(\"Wago_753_555\");\ninclude(\"Wago_753_530\");\ninclude(\"Wago_750_1500\");\ninclude(\"RelaisSwitch\");\ninclude(\"Standard\");\n\nfunction WillichTestingDevice()\n{\n	/**\n	 * Delay in ms after selecting analog input\n	 * before measuring voltage.\n	 */\n	this.measureDelay = 50;\n\n	/**\n	 * Wago Modbus device \n	 */\n	this.A200 = mb;\n\n	/**\n	 * Wago 0-30V analog input\n	 */\n	this.A203 = new Wago_750_483(this.A200, 0);\n\n	/**\n	 * Wago 4-20mA analog input\n	 */\n	this.A204 = new Wago_753_455(this.A200, 2);\n\n	/**\n	 * Wago 4-20mA analog output\n	 */\n	this.A202 = new Wago_753_555(this.A200, 0);\n\n	/**\n	 * Wago 8 channel digital input\n	 */\n	this.A201 = new Wago_753_530(this.A200, 0);\n\n	/**\n	 * Wago 16 channel digital input\n	 */\n	this.A205 = new Wago_750_1500(this.A200, 8);\n\n	/**\n	 * Wago 16 channel digital input\n	 */\n	this.A206 = new Wago_750_1500(this.A200, 24);\n\n	/**\n	 * Relais Switch PCB 1\n	 */\n	this.A310 = new RelaisSwitch(this.A200, 8,9,10,11,12,13);\n\n	/**\n	 * Relais switch PCB 2\n	 */\n	this.A320 = new RelaisSwitch(this.A200, 14,15,16,17,18,19);\n\n	/**\n	 * Relais Switch PCB 3\n	 */\n	this.A330 = new RelaisSwitch(this.A200, 24,25,26,27,28,29);\n\n	/**\n	 * Relais switch PCB 4\n	 */\n	this.A340 = new RelaisSwitch(this.A200, 30,31,32,33,34,35);\n\n	/**\n	 * Get voltage from device A310\n	 * @param index Number of analog input\n	 */\n	this.get2AI = function(index) {\n		if(index > 24 || index < 1) // 25-32 are reserved for foam/level\n			return false;\n		result = this.A310.select(index);\n		sleep_ms(this.measureDelay);\n		value  = this.A203.channel1();\n		this.A310.unselect();\n\n		if(result !== false && value !== false)\n			return value;\n\n		return false;\n	}\n\n	/**\n	 * Get voltage from device A320\n	 * @param index Number of analog input\n	 */\n	this.get3AI = function(index) {\n		if(index > 24 || index < 1) // 25-32 are reserved for foam/level\n			return false;\n		result = this.A320.select(index);\n		sleep_ms(this.measureDelay);\n		value  = this.A203.channel2();\n		this.A320.unselect();\n\n		if(result !== false && value !== false)\n			return value;\n\n		return false;\n	}\n\n	/**\n	 * Set Foam/Level resistor\n	 * @param index Number of analog output\n	 * @param value 0 for LOW and 1 for HIGH\n	 */\n	this.set2AO = function(index, value) {\n		if(index > 4 || index < 1)\n			return false;\n\n		relais = 25 + index * 2 - 2 + value;\n\n		if(value) { // Set to HIGH\n			return this.A310.select(relais+1);\n		} else {	// Set to LOW\n			return this.A310.select(relais);\n		}\n	}\n\n	/**\n	 * Set Foam/Level resistor\n	 * @param index Number of analog output\n	 * @param value 0 for LOW and 1 for HIGH\n	 */\n	this.set3AO = function(index, value) {\n		if(index > 4 || index < 1)\n			return false;\n\n		relais = 25 + index * 2 - 2 + value;\n\n		if(value) { // Set to HIGH\n			return this.A320.select(relais+1);\n		} else {	// Set to LOW\n			return this.A320.select(relais);\n		}\n	}\n\n	/**\n	 * Get value from wago analog input devices\n	 * @param index Number of analog input\n	 */\n	this.get1AI = function(index) {\n		switch(index) {\n			case 1: return this.A203.channel1();\n			case 2: return this.A203.channel2();\n			case 3: return this.A204.channel1();\n			case 4: return this.A204.channel2();\n			case 5: return this.A204.channel3();\n			case 6: return this.A204.channel4();\n		}\n\n		return false;\n	}\n\n	/**\n	 * Set value of wago analog output devices\n	 * @param index Number of analog output\n	 */\n	this.set1AO = function(index, value) {\n		switch(index) {\n			case 1: return this.A202.channel1(value);\n			case 2: return this.A202.channel2(value);\n			case 3: return this.A202.channel3(value);\n			case 4: return this.A202.channel4(value);\n		}\n\n		return false;\n	}\n\n	/**\n	 * Get value from wago digital input devices\n	 * @param index Number of digital input\n	 */\n	this.set1DO = function(index, state) {\n		switch(index) { // 753-430 removed!\n			case 1:	return this.A201.channel1(state);\n			case 2:	return this.A201.channel2(state);\n			case 3:	return this.A201.channel3(state);\n			case 4:	return this.A201.channel4(state);\n			case 5:	return this.A201.channel5(state);\n			case 6:	return this.A201.channel6(state);\n			case 7:	return this.A201.channel7(state);\n			case 8:	return this.A201.channel8(state);	\n\n			case 9:		return this.A205.channel1(state);\n			case 10:	return this.A205.channel2(state);\n			case 11:	return this.A205.channel3(state);\n			case 12:	return this.A205.channel4(state);\n			case 13:	return this.A205.channel5(state);\n			case 14:	return this.A205.channel6(state);\n			case 15:	return this.A205.channel7(state);\n			case 16:	return this.A205.channel8(state);\n			case 17:	return this.A205.channel9(state);\n			case 18:	return this.A205.channel10(state);\n			case 19:	return this.A205.channel11(state);\n			case 20:	return this.A205.channel12(state);\n			case 21:	return this.A205.channel13(state);\n			case 22:	return this.A205.channel14(state);\n			case 23:	return this.A205.channel15(state);\n			case 24:	return this.A205.channel16(state);\n\n			case 25:	return this.A206.channel1(state);\n			case 26:	return this.A206.channel2(state);\n			case 27:	return this.A206.channel3(state);\n			case 28:	return this.A206.channel4(state);\n			case 29:	return this.A206.channel5(state);\n			case 30:	return this.A206.channel6(state);\n			case 31:	return this.A206.channel7(state);\n			case 32:	return this.A206.channel8(state);\n			case 33:	return this.A206.channel9(state);\n			case 34:	return this.A206.channel10(state);\n			case 35:	return this.A206.channel11(state);\n			case 36:	return this.A206.channel12(state);\n			case 37:	return this.A206.channel13(state);\n			case 38:	return this.A206.channel14(state);\n			case 39:	return this.A206.channel15(state);\n			case 40:	return this.A206.channel16(state);\n\n		}\n\n		return false;\n	}\n\n	/**\n	 * Get value from wago digital input devices\n	 * @param index Number of digital input\n	 */\n	this.get1DI = function(index) {\n		/*switch(index) { // 753-430 removed!\n			case 1:	return this.A201.channel1();\n			case 2:	return this.A201.channel2();\n			case 3:	return this.A201.channel3();\n			case 4:	return this.A201.channel4();\n			case 5:	return this.A201.channel5();\n			case 6:	return this.A201.channel6();\n			case 7:	return this.A201.channel7();\n			case 8:	return this.A201.channel8();	\n		}*/\n\n		return false;\n	}\n\n}','2016-06-11 09:28:44',NULL,0,0,1),(13,'Wago_753_455','4 Channel Analog Input 4-20mA',2,1,'function Wago_753_455(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0009766817238432426;\n\n	this.channel1 = function() {\n		value = this.device.readInputRegisters(this.addr,   1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel2 = function() {\n		value = this.device.readInputRegisters(this.addr+1, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel3 = function() {\n		value = this.device.readInputRegisters(this.addr+2, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel4 = function() {\n		value = this.device.readInputRegisters(this.addr+3, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n}','2016-06-13 06:30:20',NULL,0,0,1),(14,'Wago_753_555','4 Channel Analog Output 4-20mA',2,1,'function Wago_753_555(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0004882961516159551;\n\n	this.channel1 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr,  value);\n	}\n\n	this.channel2 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+1, value);\n	}\n\n	this.channel3 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+2, value);\n	}\n\n	this.channel4 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+3, value);\n	}\n}','2016-06-13 06:30:59',NULL,0,0,1),(15,'Wago_753_430','8 Channel Digital Inputs 24V',2,1,'function Wago_753_430(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n\n	this.channel1 = function() {\n		result = this.device.readInputStatus(this.addr, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel2 = function() {\n		result = this.device.readInputStatus(this.addr+1, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel3 = function() {\n		result = this.device.readInputStatus(this.addr+2, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel4 = function() {\n		result = this.device.readInputStatus(this.addr+3, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel5 = function() {\n		result = this.device.readInputStatus(this.addr+4, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel6 = function() {\n		result = this.device.readInputStatus(this.addr+5, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel7 = function() {\n		result = this.device.readInputStatus(this.addr+6, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel8 = function() {\n		result = this.device.readInputStatus(this.addr+7, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n}','2016-06-13 09:19:38',NULL,1,0,1),(16,'Wago_753_530','8 Channel Digital Outputs 24V',2,1,'function Wago_753_530(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n\n	this.channel1 = function(state) {\n		return this.device.forceSingleCoil(addr, state);\n	}\n\n	this.channel2 = function(state) {\n		return this.device.forceSingleCoil(addr+1, state);\n	}\n\n	this.channel3 = function(state) {\n		return this.device.forceSingleCoil(addr+2, state);\n	}\n\n	this.channel4 = function(state) {\n		return this.device.forceSingleCoil(addr+3, state);\n	}\n\n	this.channel5 = function(state) {\n		return this.device.forceSingleCoil(addr+4, state);\n	}\n\n	this.channel6 = function(state) {\n		return this.device.forceSingleCoil(addr+5, state);\n	}\n\n	this.channel7 = function(state) {\n		return this.device.forceSingleCoil(addr+6, state);\n	}\n\n	this.channel8 = function(state) {\n		return this.device.forceSingleCoil(addr+7, state);\n	}\n}','2016-06-18 07:23:27',NULL,1,0,1),(17,'Wago_750_1500','16 Channel Digital Outputs 24V',2,1,'function Wago_750_1500(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n\n	this.channel1 = function(state) {\n		return this.device.forceSingleCoil(addr, state);\n	}\n\n	this.channel2 = function(state) {\n		return this.device.forceSingleCoil(addr+1, state);\n	}\n\n	this.channel3 = function(state) {\n		return this.device.forceSingleCoil(addr+2, state);\n	}\n\n	this.channel4 = function(state) {\n		return this.device.forceSingleCoil(addr+3, state);\n	}\n\n	this.channel5 = function(state) {\n		return this.device.forceSingleCoil(addr+4, state);\n	}\n\n	this.channel6 = function(state) {\n		return this.device.forceSingleCoil(addr+5, state);\n	}\n\n	this.channel7 = function(state) {\n		return this.device.forceSingleCoil(addr+6, state);\n	}\n\n	this.channel8 = function(state) {\n		return this.device.forceSingleCoil(addr+7, state);\n	}\n\n	this.channel9 = function(state) {\n		return this.device.forceSingleCoil(addr+8, state);\n	}\n\n	this.channel10 = function(state) {\n		return this.device.forceSingleCoil(addr+9, state);\n	}\n\n	this.channel11 = function(state) {\n		return this.device.forceSingleCoil(addr+10, state);\n	}\n\n	this.channel12 = function(state) {\n		return this.device.forceSingleCoil(addr+11, state);\n	}\n\n	this.channel13 = function(state) {\n		return this.device.forceSingleCoil(addr+12, state);\n	}\n\n	this.channel14 = function(state) {\n		return this.device.forceSingleCoil(addr+13, state);\n	}\n\n	this.channel15 = function(state) {\n		return this.device.forceSingleCoil(addr+14, state);\n	}\n\n	this.channel16 = function(state) {\n		return this.device.forceSingleCoil(addr+15, state);\n	}\n\n}','2016-06-18 07:47:47',NULL,1,0,1),(19,'SelfTest_Willich','',2,0,'include(\"Standard\");\ninclude(\"WillichTestingDevice\");\nincludeIface(\"SelfTest_Willich\");\n\nWTD = new WillichTestingDevice();\ncurrentIndex = 1;\ncurrentBoard = 2;\nchanged = true;\n\nfunction outputs()\n{\n	includeIface(\"SelfTest_Willich_Outputs\");\n	while(true) {\n		button = signalCatch(\"btnBack\");\n		if(button !== false) break;\n\n		button = signalCatch(\"spn1AO1\", \"property\");\n		if(button !== false) {\n			result = WTD.set1AO(1, parseFloat(button));\n			if(result === false) send(\"spn1AO1\", \"value\", button);\n		}\n\n		button = signalCatch(\"spn1AO2\", \"property\");\n		if(button !== false) {\n			result = WTD.set1AO(2, parseFloat(button));\n			if(result === false) send(\"spn1AO2\", \"value\", button);\n		}\n\n		button = signalCatch(\"spn1AO3\", \"property\");\n		if(button !== false) {\n			result = WTD.set1AO(3, parseFloat(button));\n			if(result === false) send(\"spn1AO3\", \"value\", button);\n		}\n\n		button = signalCatch(\"spn1AO4\", \"property\");\n		if(button !== false) {\n			result = WTD.set1AO(4, parseFloat(button));\n			if(result === false) send(\"spn1AO4\", \"value\", button);\n		}\n\n		sleep_ms(10);\n	}\n}\n\nfunction inputs()\n{\n	includeIface(\"SelfTest_Willich_Inputs\");\n	while(true) {\n		value1AI1 = WTD.get1AI(1);\n\n		if(value1AI1 !== false) {\n			value1AI2 = WTD.get1AI(2);\n			value1AI3 = WTD.get1AI(3);\n			value1AI4 = WTD.get1AI(4);\n			value1AI5 = WTD.get1AI(5);\n			value1AI6 = WTD.get1AI(6);\n\n			if(value1AI1 !== false) value1AI1 = value1AI1.toFixed(2);\n			if(value1AI2 !== false) value1AI2 = value1AI2.toFixed(2);\n			if(value1AI3 !== false) value1AI3 = value1AI3.toFixed(2);\n			if(value1AI4 !== false) value1AI4 = value1AI4.toFixed(2);\n			if(value1AI5 !== false) value1AI5 = value1AI5.toFixed(2);\n			if(value1AI6 !== false) value1AI6 = value1AI6.toFixed(2);\n\n			send(\"txt1AI1\", \"text\", value1AI1);\n			send(\"txt1AI2\", \"text\", value1AI2);\n			send(\"txt1AI3\", \"text\", value1AI3);\n			send(\"txt1AI4\", \"text\", value1AI4);\n			send(\"txt1AI5\", \"text\", value1AI5);\n			send(\"txt1AI6\", \"text\", value1AI6);\n\n			sleep_ms(100);\n		} else {\n			send(\"txt1AI1\", \"text\", \"ERROR\");\n			send(\"txt1AI2\", \"text\", \"ERROR\");\n			send(\"txt1AI3\", \"text\", \"ERROR\");\n			send(\"txt1AI4\", \"text\", \"ERROR\");\n			send(\"txt1AI5\", \"text\", \"ERROR\");\n			send(\"txt1AI6\", \"text\", \"ERROR\");\n		}\n\n		button = signalCatch(\"btnBack\");\n		if(button !== false) break;\n\n		button = signalCatch(\"spnAIsecond\", \"property\");\n		if(button !== false) {\n			currentIndex = parseInt(button);\n			send(\"spnAIsecond\", \"value\", currentIndex);\n			changed = true;\n		}\n\n		button = signalCatch(\"spnAIfirst\", \"property\");\n		if(button !== false) {\n			currentBoard = parseInt(button);\n			send(\"spnAIfirst\", \"value\", currentBoard);\n			changed	= true;\n		}\n\n		if(changed) { \n			changed = false;\n			WTD.unselect();\n			switch(currentBoard) {\n				case 2:\n					print(\"2AI\" + currentIndex.toString() + \"\\n\");\n					WTD.A310.select(currentIndex);\n				break;\n				case 3:\n					print(\"3AI\" + currentIndex.toString() + \"\\n\");\n					WTD.A320.select(currentIndex);\n				break;\n				case 4:\n					print(\"4AI\" + currentIndex.toString() + \"\\n\");\n					WTD.A330.select(currentIndex);\n				break;\n				case 5:\n					print(\"5AI\" + currentIndex.toString() + \"\\n\");\n					WTD.A340.select(currentIndex);\n				break;\n			}\n		}\n\n	}\n}\n\nincludeIface(\"SelfTest_Willich\");\n\nwhile(true) {\n	\n\n	button = signalCatch(\"btnInputs\");\n	if(button !== false) { inputs();  includeIface(\"SelfTest_Willich\"); }\n\n	button = signalCatch(\"btnOutputs\");\n	if(button !== false) { outputs(); includeIface(\"SelfTest_Willich\"); }\n\n	sleep_ms(1000);\n}\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n','2016-06-22 11:40:35',NULL,1000,0,1),(20,'SSH Hang Test','',2,0,'include(\"standard\");\ninclude(\"dcu4\");\n\nvar dcu4 = new DCU4(ssh);\n\nwhile(true) {\n	if(dcu4.isAvailable()) {\n		print(\"ONLINE!\");\n	} else {\n		print(\"OFFLINE!\");\n	}\n	sleep(1);\n}\n/*\nwhile(true) {\n	if(dcu4.isOnline()) print(dcu4.getConfigId());\nelse print(\"OFFLINE!\");\n	sleep_ms(100);\n}*/\n/*\nwhile(true) {\ntest();\nsleep_ms(10);\n}*/','2016-09-18 10:22:20',NULL,1000,0,1),(21,'DCU4_Start','DCU4 start page',2,1,'function DCU4_Start()\n{\n	this.show = function() {\n		includeIface(\"DCU4_Start\");\n	}\n\n	this.reset = function() {\n		this.setAvailable(false);\n		this.setOnline(false);\n		this.setMains(false);\n\n		this.setTitle(\"Device overview\");\n		this.setFirmware(\"N/A\");\n		this.setConfig(\"N/A\");\n		this.setAdapter(\"N/A\");\n		this.setDevice(\"Please connect device...\");\n		this.setAuthor(\"N/A\");\n\n		this.enableButtonRun(false);\n		this.changed = false;\n	}\n\n	this.setTitle = function(text) { this.changed = true; send(\"lblTitle\", \"text\", text); }\n	this.setFirmware = function(text) { this.changed = true; send(\"lblFirmware\", \"text\", text); }\n	this.setConfig = function(text) { this.changed = true; send(\"lblConfig\", \"text\", text); }\n	this.setAuthor = function(text) { this.changed = true; send(\"lblAuthor\", \"text\", text); }\n	this.setAdapter = function(text) { this.changed = true; send(\"lblAdapter\", \"text\", text); }\n	this.setDevice = function(text) { this.changed = true; send(\"lblDevice\", \"text\", text); }\n\n	this.setAvailable = function(state) {\n		this.changed = true;\n		if(state) {\n			send(\"lblSsh\", \"text\", \"Online\");\n			send(\"lblSsh\", \"color\", \"#00FF00\");\n		} else {\n			send(\"lblSsh\", \"text\", \"Offline\");\n			send(\"lblSsh\", \"color\", \"#FF0000\");\n		}\n	}\n\n	this.setOnline = function(state) {\n		this.changed = true;\n		if(state) {\n			send(\"lblState\", \"text\", \"Online\");\n			send(\"lblState\", \"color\", \"#00FF00\");\n		} else {\n			send(\"lblState\", \"text\", \"Offline\");\n			send(\"lblState\", \"color\", \"#FF0000\");\n		}\n	}\n\n	this.setMains = function(state) {\n		this.changed = true;\n		if(state) {\n			send(\"lblMains\", \"text\", \"Connected\");\n			send(\"lblMains\", \"color\", \"#00FF00\");\n		} else {\n			send(\"lblMains\", \"text\", \"Disconnected\");\n			send(\"lblMains\", \"color\", \"#FF0000\");\n		}\n	}\n\n	this.enableButtonRun = function(state) {\n		this.changed = true;\n		if(state) {\n			send(\"btnRun\", \"enabled\", \"true\");\n		} else {\n			send(\"btnRun\", \"enabled\", \"false\");\n		}\n	}\n}','2016-10-22 17:44:12',NULL,0,0,1),(22,'Willich_Test','',2,0,'include(\"Standard\");\ninclude(\"DCU4\");\ninclude(\"DCU4_Start\");\n\ndcu4 = new DCU4(ssh);\ndcu4_start = new DCU4_Start();\n\ndcu4_start_iface = function() {\n	dcu4_start.reset();\n}\ndcu4_start.show();\ndcu4_start.reset();\n\nwhile(true) {\n	// Test if buton is pressed\n	button = signalCatch(\"btnRun\");\n	if(button !== false) {\n		print(\"RUN TEST HERE!!!\");\n	}\n\n	// Test what dcu system is online\n	if(dcu4.isAvailable()) {\n		dcu4_start.setAvailable(true);\n\n		if(dcu4.isOnline()) {\n			// Get dcu4 values here\n			dcu4_start.setOnline(true);\n\n			config   = dcu4.getConfigId();\n			firmware = dcu4.getFirmware();\n			author   = dcu4.getAuthor()\n\n			if(config === false || firmware === false || author === false) {\n				print(\"Error getting device informations\");\n				sleep(1);\n				continue; \n			}\n\n			dcu4_start.setConfig(config);\n			dcu4_start.setFirmware(firmware);\n			dcu4_start.setAuthor(author);\n\n			// Detect adapter here!\n			// Detect if mains is required and if its connected\n		}\n	} else {\n		dcu4_start.reset();\n	}\n\n	sleep(1);\n}','2016-10-23 16:19:54',NULL,1000,1,1);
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

-- Dump completed on 2016-10-23 18:33:08
