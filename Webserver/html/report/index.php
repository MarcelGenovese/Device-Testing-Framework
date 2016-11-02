<?php
error_reporting(E_ALL & ~E_NOTICE);

require_once('../../entity/Account.php');
require_once('../../entity/Test.php');
require_once('../../entity/Report.php');
require_once('../../entity/Template.php');
require_once('../../bootstrap.php');

$result = array();
preg_match('/([0-9]+)/', $_GET['path'], $result);
$requestedReportId = $result[1];

if(!$requestedReportId) {
    echo "No ReportId specified.";
    exit(1);
}

$reportRepo = $entityManager->getRepository('Report');
$report = $reportRepo->find($requestedReportId);
if($report === NULL) {
    echo "Report not found with id: $requestedReportId";
    exit(1);
}

$fileName = "/home/willich/data/net/{$report->getUid()}.pdf";
if(file_exists($fileName)) {
    header("Content-type:application/pdf");
    header("Content-Disposition:inline;filename='{$report->getUid()}.pdf'");
    echo file_get_contents($fileName);
    exit(0);
}


$templateRepo = $entityManager->getRepository('Template');
$template = $templateRepo->findOneBy(array('name' => $report->getTemplate()));


if($template === NULL) {
    echo "Template not found with name: {$result->getTemplate()}";
    exit(1);
}


/*echo "Title: {$result->getTitle()}\n";
foreach($result->getTests() as $test)
{
        echo "{$test->getTitle()}\n";
}

*/

ob_clean();
ob_start();
eval('?>' . $template->getCode() . '<?php');
$html = ob_get_clean();

$file = tempnam("/tmp", "dtf_").".html";
if(file_put_contents($file, $html) === FALSE)
{
    echo "Error writing to temp file $file";
    exit(1);
}

if(!$report->getFinished()) {
    echo file_get_contents($file);
    exit(0);
}

system("html2pdf $file $fileName");
if(file_exists($fileName)) {
    header("Content-type:application/pdf");
    header("Content-Disposition:inline;filename='{$report->getUid()}.pdf'");
    echo file_get_contents($fileName);
    exit(0);
}

echo "Error converting HTML to PDF.<br />Source: $file<br />Target: $fileName";
