-- MySQL dump 10.13  Distrib 5.7.9, for Win64 (x86_64)
--
-- Host: 127.0.0.1    Database: dtf
-- ------------------------------------------------------
-- Server version	5.7.10-log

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
INSERT INTO `account` VALUES (2,'marcelgenovese','64245d52c7384994467f0a17f49219fe4bcb666ed2bae8212b62b2233bf2762f480ae7b320116cc83715ae496b89a295e5b1a1bfb4d8cb9023a35c6e92c5993c','=)(Tn','2015-12-22 14:02:42','2016-06-15 08:35:04','Marcel','Genovese','MaGe',1),(3,'anatolisaiz','b35ea662099b75c917acf8b862e71b87f22929f7c1a83bd64dd607cc3a12e7bae941a699755b53dc6415eca78cf4fe20cfc000caf0c64cc4c4aa15676e0d9023','NOTIM','2016-04-16 17:24:38','2016-06-12 11:09:32','Anatoli','Saiz','AnSa',2),(4,'test','26ce655757eb617e4d11a65a81b26b7a4ed50dd3812c6fac7e94b28e16e52735a18bfde1faf251b281155ca230c140e7941f0ea6dc36d1be84b582b5c8ddb5eb','NOTIM','2016-04-17 09:43:32','2016-05-15 05:58:50','test','test','test',2);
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
) ENGINE=InnoDB AUTO_INCREMENT=15 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `interface`
--

LOCK TABLES `interface` WRITE;
/*!40000 ALTER TABLE `interface` DISABLE KEYS */;
INSERT INTO `interface` VALUES (11,'Test','1000','import QtQuick.Controls 1.4\nimport QtQuick 2.5\n\nRectangle {\n	color: \"transparent\";\n\n	Button {\n		text: \"Hallo\"\n		anchors.centerIn: parent\n	}\n}',2,'2016-06-11 19:22:59',NULL,1),(12,'default_not_loaded','1000','import QtQuick.Controls 1.4\nimport QtQuick 2.5\n\nItem {\n	Label {\n		text: qsTr(\"Program not loaded!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:29',NULL,0),(13,'default_not_running','1000','import QtQuick.Controls 1.4\nimport QtQuick 2.5\n\nItem {\n	Label {\n		text: qsTr(\"Program not running!\")\n		anchors.centerIn: parent\n		font.pixelSize: 40;\n	}\n}',2,'2016-06-12 01:45:39',NULL,0),(14,'default_form_test','1000','import QtQuick.Controls 1.4\nimport QtQuick.Layouts 1.1\nimport QtQuick 2.5\n\nItem {\n	GridLayout {\n		id: grid\n		width: 500\n		height: 300\n		columns: 2\n\n		anchors.centerIn: parent\n\n		Label {\n			text: \"{testTitle}\"\n		}\n	}\n}',2,'2016-06-12 08:55:53',NULL,0);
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
) ENGINE=InnoDB AUTO_INCREMENT=16 DEFAULT CHARSET=utf8;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `program`
--

LOCK TABLES `program` WRITE;
/*!40000 ALTER TABLE `program` DISABLE KEYS */;
INSERT INTO `program` VALUES (1,'DCU4','DCU4 Controlling over SSH',2,1,'function DCU4(ssh)\n{\n	this.DI = \"/di/\";\n	this.DO = \"/do/\";\n	this.AI = \"/ai/\";\n	this.AO = \"/ao/\";\n\n	this.ssh = ssh;\n	this.dcumancmd = \"/app/bin/dcumancmd \";\n\n	// Generate commandline from parameters\n	this.getCmd = function(type, id, value) {\n		id--;\n		manval = \"manstate\";\n		if(type == this.AO || type == this.AI)\n			manval = \"manval\";\n		cmd =  this.dcumancmd + type + id + \"/mode_multi 131072 && \";\n		cmd += this.dcumancmd + type + id + \"/\" + manval + \" \" + value;\n\n		return cmd;\n	}\n\n	// Test if DCU4 System is available.\n	this.isAvailable = function() {\n		if(this.ssh.exec(\"echo test\")) {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Test if DCU4 System is online (successfully booted up).\n	this.isOnline = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/system/status\");\n		if(result[0] == \"3\" || result[0] == \"2\") {\n			return true;\n		}\n\n		return false;\n	}\n\n	// Read configuration string\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/config_id\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Read firmware string\n	this.getFirmware = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/firmware\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Read configuration author\n	this.getConfigId = function() {\n		result = this.ssh.exec(this.dcumancmd + \"/config/author\");\n\n		if(result[1].length) return false;\n		return result[0];\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVal = function(type, id, value) {\n		result = this.ssh.exec(this.getCmd(type, id, value));\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Set DI/DO/AO/AI Manual Value\n	this.setManVals = function(items) {\n		var cmd = \"\";\n		getCmd = this.getCmd;\n		dcumancmd = this.dcumancmd;\n		AO = this.AO;\n		DI = this.DI;\n		DO = this.DO;\n		AI = this.AI;\n\n		items.forEach(function(item, index, obj) {\n			cmd += getCmd(item.type, item.id, item.value) + \" &&\";\n		}); \n\n		cmd = cmd.substring(0, cmd.length-3);\n\n		result = this.ssh.exec(cmd);\n		if(result[1].length) {\n			return result[1];\n		}\n\n		return true;\n	}\n\n	// Get value from In- or Output\n	this.getValue = function(type, id) {\n		id--;\n		result = this.ssh.exec(this.dcumancmd + type + id + \"/value\");\n		if(result[1].length) {\n			return false;\n		}\n\n		return result[0];\n	}\n	\n}','2016-04-15 14:41:24',NULL,55,0,NULL),(2,'Biostat B 2nd','Testing of Biostat B 2nd in all it\'s Variants',3,0,'include(\"standard\");\ninclude(\"dcu4\");\ninclude(\"dtf\");\n\nvar dcu4 = new DCU4(ssh);\n\nios = [\n	{type:dcu4.DO, id:1, value:100.0},\n	{type:dcu4.DO, id:2, value:100.0},\n	{type:dcu4.DO, id:3, value:100.0},\n	{type:dcu4.DO, id:4, value:100.0},\n	{type:dcu4.DO, id:5, value:100.0},\n	{type:dcu4.DO, id:6, value:100.0},\n	{type:dcu4.DO, id:7, value:100.0},\n	{type:dcu4.DO, id:8, value:100.0},\n	{type:dcu4.DO, id:10, value:100.0},\n	{type:dcu4.DO, id:11, value:100.0},\n	{type:dcu4.DO, id:12, value:100.0},\n\n	{type:dcu4.DO, id:17, value:100.0},\n	{type:dcu4.DO, id:18, value:100.0},\n	{type:dcu4.DO, id:19, value:100.0},\n	{type:dcu4.DO, id:20, value:100.0},\n	{type:dcu4.DO, id:21, value:100.0},\n	{type:dcu4.DO, id:22, value:100.0},\n	{type:dcu4.DO, id:23, value:100.0},\n	{type:dcu4.DO, id:24, value:100.0},\n	{type:dcu4.DO, id:26, value:100.0},\n	{type:dcu4.DO, id:27, value:100.0},\n	{type:dcu4.DO, id:28, value:100.0},\n\n	{type:dcu4.AO, id:1, value:5.0},\n	{type:dcu4.AO, id:2, value:6.0},\n	{type:dcu4.AO, id:3, value:7.0},\n	{type:dcu4.AO, id:4, value:8.0},\n	{type:dcu4.AO, id:5, value:9.0},\n	{type:dcu4.AO, id:6, value:10.0},\n	{type:dcu4.AO, id:7, value:11.0},\n	{type:dcu4.AO, id:8, value:12.0},\n	{type:dcu4.AO, id:9, value:6.0},\n	{type:dcu4.AO, id:10, value:7.0},\n	{type:dcu4.AO, id:11, value:8.0},\n	{type:dcu4.AO, id:12, value:9.0},\n	{type:dcu4.AO, id:13, value:10.0},\n	{type:dcu4.AO, id:14, value:11.0},	\n	{type:dcu4.AO, id:15, value:12.0},\n	{type:dcu4.AO, id:16, value:13.0},\n];\n\nwhile(true) {\n	if(dcu4.isOnline()) {\n		print(dcu4.setManVals(ios));\n		sleep(9);\n	} else {\n		print(\"OFFLINE!\");\n	}\n	sleep(1);\n}\n/*\nwhile(true) {\n	if(dcu4.isOnline()) print(dcu4.getConfigId());\nelse print(\"OFFLINE!\");\n	sleep_ms(100);\n}*/\n/*\nwhile(true) {\ntest();\nsleep_ms(10);\n}*/','2016-04-16 17:26:43',NULL,1000,0,NULL),(3,'Development','For development purposes only',3,0,'include(\"Standard\");\ninclude(\"WillichTestingDevice\");\nincludeIface(\"Test\");\n\nWDT = new WillichTestingDevice();\n\nWDT.A203.channel1(15.00);\nWDT.A203.channel2(16.00);\nWDT.A203.channel3(17.00);\nWDT.A203.channel4(18.00);\n\nwhile(true)\n{\n	print(\"1DI1: \" + WDT.get1DI(1));\n	print(\"1DI2: \" + WDT.get1DI(2));\n	print(\"1DI3: \" + WDT.get1DI(3));\n	print(\"1DI4: \" + WDT.get1DI(4));\n	print(\"1DI5: \" + WDT.get1DI(5));\n	print(\"1DI6: \" + WDT.get1DI(6));\n	print(\"1DI7: \" + WDT.get1DI(7));\n	print(\"1DI8: \" + WDT.get1DI(8));\n\n	value = WDT.get1AI(1); if(value === false) value = 0.0;\n	print(\"1AI1: \" + value.toFixed(2) + \"V\");\n	value = WDT.get1AI(2); if(value === false) value = 0.0;\n	print(\"1AI2: \" + value.toFixed(2) + \"V\");\n\n	value = WDT.get1AI(3); if(value === false) value = 0.0;\n	print(\"1AI3: \" + value.toFixed(2) + \"mA\");\n	value = WDT.get1AI(4); if(value === false) value = 0.0;\n	print(\"1AI4: \" + value.toFixed(2) + \"mA\");\n	value = WDT.get1AI(5); if(value === false) value = 0.0;\n	print(\"1AI5: \" + value.toFixed(2) + \"mA\");\n	value = WDT.get1AI(6); if(value === false) value = 0.0;\n	print(\"1AI6: \" + value.toFixed(2) + \"mA\");\n\n	sleep_ms(100);\n}','2016-04-16 17:27:14',NULL,1000,1,NULL),(5,'Standard','Standard functions',2,1,'// Sleep function\nfunction sleep_ms( duration ){\n    var now = new Date().getTime();\n    while(new Date().getTime() < now + duration){ /* do nothing */ } \n}\n\n// Sleep function in seconds\nfunction sleep( duration ){\n    var now = new Date().getTime();\n    while(new Date().getTime() < now + duration*1000){ /* do nothing */ } \n}\n','2016-06-01 10:02:56',NULL,0,0,1),(7,'Report','Reporting of tests.',2,1,'function Report(serial, title, description)\n{\n	// Create report\n	this.id = REPORT.create(serial, title, description);\n	this.title = title;\n	this.description = description;\n\n	// If id is 0 there is an error\n	if(this.id === 0) {\n		return false;\n	}\n\n	// Finish this report. It will be writeprotected by now.\n	this.finish = function() {\n		return REPORT.finish(this.id);\n	}\n\n	// Create new test\n	this.createTest = function(title, description, unit, min, max, expected) {\n		return REPORT.createTest(this.id, title, description, unit, min, max, expected);\n	}\n\n	// Finish test\n	this.finishTest = function(testId, result) {\n		return REPORT.finishTest(testId, result);\n	}\n\n	// Error handling\n	this.lastError = function() {\n		return REPORT.lastError();\n	}\n}','2016-06-03 16:09:57',NULL,0,0,1),(8,'RelaisSwitch','Functions for working with relais switch PCB.',2,1,'function RelaisSwitch(mbDevice, inRegAddr,\n	addr1DI, addr2DI, addr3DI, addr4DI, addr5DI, addr6DI)\n{\n	this.device = mbDevice;\n	this.input  = inRegAddr;\n\n	this.addr1  = addr1DI;\n	this.addr2  = addr2DI;\n	this.addr3  = addr3DI;\n	this.addr4  = addr4DI;\n	this.addr5  = addr5DI;\n	this.addr6  = addr6DI;\n\n	/*this.findBitPosByNum = function(bitNum) {\n		result = -1;\n		curNum = 0;\n		for(i=0; i<16; i++) {\n			if(this.mask & (1 << i)) {\n				curNum++;\n				result = i;\n\n				if(curNum == bitNum) break;\n			}\n		}\n\n		return result;\n	}*/\n\n	this.select = function(addr) {\n		addr = addr - 1;\n		result  = !this.device.forceSingleCoil(addr1DI, (addr & 1));\n		result += !this.device.forceSingleCoil(addr2DI, (addr & 2));\n		result += !this.device.forceSingleCoil(addr3DI, (addr & 4));\n		result += !this.device.forceSingleCoil(addr4DI, (addr & 8));\n		result += !this.device.forceSingleCoil(addr5DI, (addr & 16));\n\n		result += !this.device.forceSingleCoil(addr6DI, !(addr & 16));\n\n		return (result == 0) ? true : false;\n	}\n\n	this.unselect = function() {\n		result =  !this.device.forceSingleCoil(addr5DI, 1);\n		result += !this.device.forceSingleCoil(addr6DI, 1);\n\n		return (result == 0) ? true : false;\n	}\n\n	this.unselect();\n}','2016-06-11 07:24:37',NULL,0,0,1),(10,'Wago_750_483','Measure voltages from 0 to 30V',2,1,'function Wago_750_483(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0018312782322061;\n\n	this.channel1 = function() {\n		value = this.device.readInputRegisters(this.addr, 1);\n		return (value === false) ? false : value[0] * this.res;\n	}\n\n	this.channel2 = function() {\n		value = this.device.readInputRegisters(this.addr+1, 1);\n		return (value === false) ? false : value[0] * this.res;\n	}\n}','2016-06-11 09:08:40',NULL,0,0,1),(12,'WillichTestingDevice','Willich Elektrotechnik Testing device.',2,1,'include(\"Wago_750_483\");\ninclude(\"Wago_753_455\");\ninclude(\"Wago_753_555\");\ninclude(\"Wago_753_430\");\ninclude(\"RelaisSwitch\");\ninclude(\"Standard\");\n\nvar LOW  = 0;\nvar HIGH = 1;\n\nfunction WillichTestingDevice()\n{\n	/**\n	 * Delay in ms after selecting analog input\n	 * before measuring voltage.\n	 */\n	this.measureDelay = 500;\n\n	/**\n	 * Wago Modbus device \n	 */\n	this.A200 = mb;\n\n	/**\n	 * Wago 0-30V analog input\n	 */\n	this.A201 = new Wago_750_483(this.A200, 0);\n\n	/**\n	 * Wago 4-20mA analog input\n	 */\n	this.A202 = new Wago_753_455(this.A200, 2);\n\n	/**\n	 * Wago 4-20mA analog output\n	 */\n	this.A203 = new Wago_753_555(this.A200, 0);\n\n	/**\n	 * Wago 8 channel digital input\n	 */\n	this.A204 = new Wago_753_430(this.A200, 0);\n\n	/**\n	 * Relais Switch PCB 1\n	 */\n	this.A310 = new RelaisSwitch(this.A200, 4, 0, 1, 2, 3,  4,  5);\n\n	/**\n	 * Relais switch PCB 2\n	 */\n	this.A320 = new RelaisSwitch(this.A200, 4, 6, 7, 8, 9, 10, 11);\n\n	/**\n	 * Get voltage from device A310\n	 * @param index Number of analog input\n	 */\n	this.get2AI = function(index) {\n		if(index > 24 || index < 1) // 25-32 are reserved for foam/level\n			return false;\n		result = this.A310.select(index);\n		sleep_ms(this.measureDelay);\n		value  = this.A201.channel1();\n		this.A310.unselect();\n\n		if(result !== false && value !== false)\n			return value.toFixed(2);\n\n		return false;\n	}\n\n	/**\n	 * Get voltage from device A320\n	 * @param index Number of analog input\n	 */\n	this.get3AI = function(index) {\n		if(index > 24 || index < 1) // 25-32 are reserved for foam/level\n			return false;\n		result = this.A320.select(index);\n		sleep_ms(this.measureDelay);\n		value  = this.A201.channel2();\n		this.A320.unselect();\n\n		if(result !== false && value !== false)\n			return value.toFixed(2);\n\n		return false;\n	}\n\n	/**\n	 * Set Foam/Level resistor\n	 * @param index Number of analog output\n	 * @param value 0 for LOW and 1 for HIGH\n	 */\n	this.set2AO = function(index, value) {\n		if(index > 4 || index < 1)\n			return false;\n\n		relais = 25 + index * 2 - 2 + value;\n\n		if(value) { // Set to HIGH\n			return this.A310.select(relais+1);\n		} else {	// Set to LOW\n			return this.A310.select(relais);\n		}\n	}\n\n	/**\n	 * Set Foam/Level resistor\n	 * @param index Number of analog output\n	 * @param value 0 for LOW and 1 for HIGH\n	 */\n	this.set3AO = function(index, value) {\n		if(index > 4 || index < 1)\n			return false;\n\n		relais = 25 + index * 2 - 2 + value;\n\n		if(value) { // Set to HIGH\n			return this.A320.select(relais+1);\n		} else {	// Set to LOW\n			return this.A320.select(relais);\n		}\n	}\n\n	/**\n	 * Get value from wago analog input devices\n	 * @param index Number of analog input\n	 */\n	this.get1AI = function(index) {\n		switch(index) {\n			case 1: return this.A201.channel1();\n			case 2: return this.A201.channel2();\n			case 3: return this.A202.channel1();\n			case 4: return this.A202.channel2();\n			case 5: return this.A202.channel3();\n			case 6: return this.A202.channel4();\n		}\n\n		return false;\n	}\n\n	/**\n	 * Get value from wago digital input devices\n	 * @param index Number of digital input\n	 */\n	this.get1DI = function(index) {\n		switch(index) {\n			case 1:	return this.A204.channel1();\n			case 2:	return this.A204.channel2();\n			case 3:	return this.A204.channel3();\n			case 4:	return this.A204.channel4();\n			case 5:	return this.A204.channel5();\n			case 6:	return this.A204.channel6();\n			case 7:	return this.A204.channel7();\n			case 8:	return this.A204.channel8();	\n		}\n\n		return false;\n	}\n\n}','2016-06-11 09:28:44',NULL,0,0,1),(13,'Wago_753_455','4 Channel Analog Input 4-20mA',2,1,'function Wago_753_455(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0009766817238432426;\n\n	this.channel1 = function() {\n		value = this.device.readInputRegisters(this.addr,   1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel2 = function() {\n		value = this.device.readInputRegisters(this.addr+1, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel3 = function() {\n		value = this.device.readInputRegisters(this.addr+2, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n\n	this.channel4 = function() {\n		value = this.device.readInputRegisters(this.addr+3, 1);\n		if(value === false) return false;\n		value = (value[0] & 16383);\n		return (value == 1) ? 0.00 : value * this.res + 4;\n	}\n}','2016-06-13 06:30:20',NULL,0,0,1),(14,'Wago_753_555','4 Channel Analog Output 4-20mA',2,1,'function Wago_753_555(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n	this.res = 0.0004882961516159551;\n\n	this.channel1 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr,  value);\n	}\n\n	this.channel2 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+1, value);\n	}\n\n	this.channel3 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+2, value);\n	}\n\n	this.channel4 = function(value) {\n		value = Math.round((value - 4) / this.res);\n		return this.device.presetSingleRegister(this.addr+3, value);\n	}\n}','2016-06-13 06:30:59',NULL,0,0,1),(15,'Wago_753_430','8 Channel Digital Inputs 24V',2,1,'function Wago_753_430(mbDev, addr)\n{\n	this.addr = addr;\n	this.device = mbDev;\n\n	this.channel1 = function() {\n		result = this.device.readInputStatus(this.addr, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel2 = function() {\n		result = this.device.readInputStatus(this.addr+1, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel3 = function() {\n		result = this.device.readInputStatus(this.addr+2, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel4 = function() {\n		result = this.device.readInputStatus(this.addr+3, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel5 = function() {\n		result = this.device.readInputStatus(this.addr+4, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel6 = function() {\n		result = this.device.readInputStatus(this.addr+5, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel7 = function() {\n		result = this.device.readInputStatus(this.addr+6, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n\n	this.channel8 = function() {\n		result = this.device.readInputStatus(this.addr+7, 1);\n\n		if(result === false)\n			return false;\n\n		return (result[0]) ? 1 : 0 ;\n	}\n}','2016-06-13 09:19:38',NULL,1,0,1);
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

-- Dump completed on 2016-06-16 11:35:10
