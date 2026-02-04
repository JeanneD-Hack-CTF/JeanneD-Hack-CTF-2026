<?php
if ($_SERVER['REQUEST_METHOD'] == 'POST') {
    # Get the parameters
    $xml_file = $_POST['xml_file'];
    
    # Check if the file is an XML file
    if (strpos($xml_file, '.xml') === false) {
        echo "The file is not an XML file.";
        exit();
    }

    # Check if the file exists
    if (!file_exists($xml_file)) {
        echo "The file does not exist.";
        exit();
    }

    # Read the content of the XML file
    $xmlContent = file_get_contents($xml_file);

    # Create a new DOMDocument instance
    $dom = new DOMDocument();

    # Load the XML content with external entities enabled
    try {
        $dom->loadXML($xmlContent, LIBXML_NOENT | LIBXML_DTDLOAD | LIBXML_NOCDATA);
        echo "XML processed successfully.";
    } catch (Exception $e) {
        # Display the errors
        echo "Error: " . $e->getMessage();
    }

    # Save the XML content to a new file
    $dom->save('processed_' . $xml_file);
} else {
    echo "Invalid request.";
}
?>
