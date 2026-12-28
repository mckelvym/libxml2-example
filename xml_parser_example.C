
// #include <cstring>
// #include <cmath>
// #include <cstdlib>

// #include <iomanip>
// #include <iostream>
// #include <stdio.h>
// #include <string>
// #include <dirent.h>

#include <libxml/parser.h>
#include <libxml/tree.h>
#include <libgen.h>
#include <unistd.h>
#include <fstream>
#include <cstdio>
#include <string>

using namespace std;

char const *progname;

void print_usage ()
{
	printf ("\nUsage: %s <options>\n", progname);
	printf ("\t[-i file]\t Input xml file.\n");
	printf ("\n\n");
}

xmlNodePtr get_node_by_name (xmlNodePtr start, xmlChar* name)
{
	xmlNodePtr cur = NULL;
	for (cur = start->children; cur != NULL; cur = cur->next)
	{
		if (cur->type == XML_ELEMENT_NODE &&
		    (!xmlStrcmp (cur->name, name)))
		{
			break;
		}
	}
	return cur;
}

xmlChar* get_contents (xmlNodePtr start, xmlChar* name)
{
	xmlNodePtr n = get_node_by_name (start, name);
	return xmlNodeGetContent (n);
}

xmlChar* get_contents (xmlNodePtr node)
{
	return xmlNodeGetContent (node);
}

bool has_children (xmlNodePtr node)
{
	return node->xmlChildrenNode != NULL;
}

void print_tabs (int num)
{
	for (unsigned i = 0; i <= num; i++)
		printf ("\t");
}

void explore_children (xmlNodePtr cur, unsigned level)
{
	cur = cur->xmlChildrenNode;
	while (cur != NULL)
	{
		// Add new children and values
		if (!xmlStrcmp (cur->name, (const xmlChar*) "wheels"))
		{
			xmlNodePtr node = xmlNewTextChild (cur, NULL, (const xmlChar*) "new_keyword", (const xmlChar*) "new_value");
			xmlAttrPtr attr = xmlNewProp (node,  (const xmlChar*) "type",  (const xmlChar*) "5");
		}

		if (!has_children (cur))
		{
			if (!xmlStrcmp (cur->name, (const xmlChar*) "text"))
				printf (" %s", get_contents (cur));
			else
			{
				print_tabs (level);
				printf ("%s: %s", cur->name, get_contents (cur));
			}
		}
		else
		{
			print_tabs (level);
			if (xmlStrcmp (cur->name, (const xmlChar*) "text"))
			{
				printf ("%s", cur->name);
			}
			explore_children (cur, level+1);
		}
		cur = cur->next;
	}
}

int main (int argc, char* argv[])
{

	int opt;
	bool usage_error = false;
	string infile;

	progname = basename (argv[0]);

	while ((opt = getopt (argc, argv, "i:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'i':
			infile = optarg;
			break;
		case '?':
			usage_error = true;
			break;
		}
		if (usage_error)
		{
			print_usage ();
			exit (0);
		}
	}

	xmlDocPtr doc_ptr;
	xmlNodePtr root_node_ptr;
	xmlNodePtr cur;

	doc_ptr = xmlParseFile (infile.c_str ());
	if (doc_ptr == NULL)
	{
		fprintf (stderr, "Couldn't parse xml file.\n");
		exit (1);
	}

	root_node_ptr = xmlDocGetRootElement (doc_ptr);
	if (root_node_ptr == NULL)
	{
		fprintf (stderr, "Couldn't get document root, must be empty.\n");
		exit (1);
	}
	else if (xmlStrcmp (root_node_ptr->name, (const xmlChar*) "object_file"))
	{
		fprintf (stderr, "Wrong doc type, root != object_file.\n");
		exit (1);
	}
	else
	{
		printf ("Doc passed initial checks.\n");
	}

	cur = root_node_ptr;

	printf ("Doc structure:\n------------------------------\n");
	printf ("%s\n", cur->name);
	explore_children (cur, 0);
	xmlSaveFormatFile (infile.c_str (), doc_ptr, 1);

	return 0;
}
