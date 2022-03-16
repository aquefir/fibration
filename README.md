# Fibration

This is a tool for annotating ebooks and collections of ebooks.

Feature plans:

* Basic functionality
    * load .txt files (and maybe some other formats - html? xml? epub?)
    * scroll through and read text
    * highlight text - large sections should be able to be easily highlighted; highlighting entire chapters for visualization, etc.
    * add annotations
    * hide annotations - some annotations might be big and obstructive
    * bookmarks
    * hyperlinks in annotations
    * category annotations - think "all places where important detail X is mentioned"
    * list annotations - like category annotations, but with a serial structure
    * edit and delete annotations
    * save and load annotations
    * create links between multiple texts for comparative purposes
    * visualizations
    	* annotations across text
    	* text as hilbert curve?
    	* maybe something with a word embedding? We could do something similar to cortical.io's "semantic folding" as a locality-sensitive-hash for this.

* Social functionality
    * Accounts based on private key pairs
    * Peer management
    * Some kind of efficient content search system
    * Curation?
    * Ability to edit/extend other people's annotations. Probably with crypto-signed version control.
