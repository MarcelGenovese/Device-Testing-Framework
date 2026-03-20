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

$bodyHtml = '--PLEASE FILL $bodyHtml IN TEMPLATE--';
$footerHtml = '--PLEASE FILL $footerHtml IN TEMPLATE--';
$headerHtml = '--PLEASE FILL $hesderHtml IN TEMPLATE--';
eval($template->getCode());

$body = tempnam("/tmp", "dtf_")."_body.html";
if(file_put_contents($body, $bodyHtml) === FALSE)
{
    echo "Error writing to temp file $file";
    exit(1);
}

$header = tempnam("/tmp", "dtf_")."_header.html";
if(file_put_contents($header, $headerHtml) === FALSE)
{
    echo "Error writing to temp file $file";
    exit(1);
}

$footer = tempnam("/tmp", "dtf_")."_footer.html";
if(file_put_contents($footer, $footerHtml) === FALSE)
{
    echo "Error writing to temp file $file";
    exit(1);
}

if(!$report->getFinished()) {
    echo "Report not finished yet!";//file_get_contents($body);
    exit(0);
}

system("html2pdf --header-html $header --footer-html $footer $body $fileName");
if(file_exists($fileName)) {
    header("Content-type:application/pdf");
    header("Content-Disposition:inline;filename='{$report->getUid()}.pdf'");
    echo file_get_contents($fileName);
    exit(0);
}

echo "Error converting HTML to PDF.<br />Source: $file<br />Target: $fileName";
