# Wordmap

The goal here is to create some kind of sparse bitvector encoding of all of the words in a document. This could be used for visualization/analysis that respects the complexity of language.

Ideally, the bit vectors for two words should have a lot of overlap if the words have a similar meaning. A good proxy for meaning similarity is if there is a lot of overlap in the words that surround them.
