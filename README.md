# libxml2 Example

## About

C++ example from 2008 that reads, prints and changes an XML object file with libxml2.

## Context

[`objects.xml`](objects.xml) is a sample object file for a vehicle simulator.
It gives the start position of an object (segment, lane and waypoint), its offsets, size, wheels, steering and sensors.

## The program

[`xml_parser_example.C`](xml_parser_example.C) does these steps:

1. It reads the XML file that you give with `-i`.
2. It makes sure that the root element is `object_file`.
3. It prints the element tree, with one tab for each level. It also prints the comments.
4. It adds the child element `<new_keyword type="5">new_value</new_keyword>` to each `wheels` element.
5. It writes the changed document back to the input file.

Known limitations:

- The program changes the input file. Use a copy of `objects.xml`.
- If you give no `-i` option, the program cannot read a file and stops with an error.

## Building

The program needs libxml2 and `pkg-config`.

1. Type `make`.
2. Copy the sample: `cp objects.xml test.xml`.
3. Type `./xml_parser_example -i test.xml`.
