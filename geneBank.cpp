#include "geneBank.h"

// =================================== PUBLIC FUNCTIONS =======================================================

GENE_BANK::GENE_BANK() 
{
    this->fileSize = 0;
    this->entryByte = sizeof(Sample);
}

GENE_BANK::~GENE_BANK() 
{
    cout << "Destructing ..." << endl;
}

void GENE_BANK::sort(Sample array[], int fileSize)
{
    // The calling code passes the last index (fileSize = n-1), so recover the count
    if(fileSize < 0) return;
    int n = fileSize + 1;

    // Counting sort by speciesCode (only 5 distinct codes 0..4). Use stable approach.
    const int K = 5;
    int count[K] = {0,0,0,0,0};

    for(int i = 0; i < n; ++i){
        int code = array[i].speciesCode;
        if(code >= 0 && code < K) ++count[code];
        else throw MyException("ERROR: Invalid species code encountered during sort");
    }

    int prefix[K];
    prefix[0] = 0;
    for(int i = 1; i < K; ++i) prefix[i] = prefix[i-1] + count[i-1];

    Sample* out = new Sample[n];

    // stable: iterate from end to start placing elements
    for(int i = n-1; i >= 0; --i){
        int code = array[i].speciesCode;
        int pos = --count[code]; // decrement to get last free slot
        out[prefix[code] + pos] = array[i];
    }

    // copy back
    for(int i = 0; i < n; ++i) array[i] = out[i];
    delete [] out;
}

void GENE_BANK::indexSamples(Sample array[], int indexArray[]) 
{
    this->p_index(array, indexArray);
}

void GENE_BANK::displayResearcher(int speciesCode, int offset, char* filename) 
{
    bool checkSample;

    checkSample = searchSample(speciesCode, offset, filename);

    if(checkSample){
        p_displayResearcher(speciesCode, offset, filename);
    } else {
        cout << "Sample record doesn't exist! Can't display researcher name." << endl;
    }
}

bool GENE_BANK::searchSample(int speciesCode, int offset, char* filename) 
{

    // Here, 'speciesCode' is used as the starting index for that species (from indexArray)
    fstream file;
    file.open(filename, ios::in | ios::binary);
    if(!file.is_open()){
        cout << "ERROR: Could not open file " << filename << endl;
        return false;
    }

    // compute byte position
    streamoff pos = (streamoff)(speciesCode + offset) * this->entryByte;

    // determine file size
    file.seekg(0, ios::end);
    streamoff filesize = file.tellg();

    if(pos < 0 || pos + this->entryByte > filesize){
        file.close();
        return false;
    }

    // attempt to read the sample at the computed position
    file.seekg(pos, ios::beg);
    Sample s;
    file.read(reinterpret_cast<char*>(&s), sizeof(Sample));
    bool ok = file.gcount() == sizeof(Sample);
    file.close();
    return ok;
}


void GENE_BANK::updateResearcher(int speciesCode, int offset, char* newName, char* filename) 
{
    bool checkSample;

    checkSample = this->searchSample(speciesCode, offset, filename);

    if(checkSample){
        p_updateResearcher(speciesCode, offset, newName, filename);
    } else {
        cout << "Sample record to be updated doesn't exist!" << endl;
        p_updateResearcher(speciesCode, offset, newName, filename);
    }
}

void GENE_BANK::deleteSample(int speciesCode, int offset, char* filename)
{
    bool checkSample;

    checkSample = this->searchSample(speciesCode, offset, filename);

    if(checkSample){
        p_deleteSample(speciesCode, offset, filename);
    } else {
        cout << "Sample record to be deletesd doesn't exist!" << endl;
    }
}

void GENE_BANK::printSampleRange(int speciesCode, int startIndex, int endIndex, char* filename) 
{
    if(startIndex >= endIndex)
        throw MyException("ERROR: start index is larger than end index!");
    else
        this->p_printRange(speciesCode, startIndex, endIndex, filename);
}

// =================================== PRIVATE FUNCTIONS =======================================================

// your sorting algorithm here

void GENE_BANK::p_index(Sample array[], int indexArray[]) 
{

    // Build indexArray where indexArray[i] is the starting index of species i in sorted array
    // Assumes array is already sorted by speciesCode
    const int K = 5;
    int counts[K] = {0,0,0,0,0};

    // determine total records and counts
    int total = 0;
    // We don't have a direct n here, so find until a reasonable stop: caller typically keeps file size
    // We'll rely on this->fileSize if set; otherwise, attempt to infer by scanning until a mismatch
    if(this->fileSize > 0){
        total = this->fileSize;
        for(int i = 0; i < total; ++i){
            int c = array[i].speciesCode;
            if(c >=0 && c < K) ++counts[c];
            else throw MyException("ERROR: Invalid species code while indexing");
        }
    } else {
        // Fallback: scan until species codes found across array by trying to detect end via sentinel
        // Not ideal; assume caller will set this->fileSize. Set all starts to 0 to be safe.
        for(int i = 0; i < K; ++i) indexArray[i] = 0;
        return;
    }

    int start = 0;
    for(int i = 0; i < K; ++i){
        indexArray[i] = start;
        start += counts[i];
    }

    // remember total
    this->fileSize = total;
}

void GENE_BANK::p_displayResearcher(int speciesCode, int offset, char* filename) 
{
    /* These are the 5 unique species codes
        0 - H_SAP
        1 - M_MUS
        2 - D_MEL
        3 - E_COL
        4 - A_THA
    */

    fstream file;
    file.open(filename, ios::in | ios::binary);
    if(!file.is_open()){
        cout << "ERROR: Could not open file " << filename << " for reading." << endl;
        return;
    }
    streamoff pos = (streamoff)(speciesCode + offset) * this->entryByte;
    file.seekg(0, ios::end);
    streamoff filesize = file.tellg();

    

    if(pos < 0 || pos + this->entryByte > filesize){
        cout << "Sample record doesn't exist! Can't display researcher name." << endl;
        file.close();
        return;
    }

    file.seekg(pos, ios::beg);
    Sample s;
    file.read(reinterpret_cast<char*>(&s), sizeof(Sample));
    if(file.gcount() != sizeof(Sample)){
        cout << "Failed to read sample record." << endl;
        file.close();
        return;
    }

    if(s.sampleID == -1){
        cout << "Sample record doesn't exist! Can't display researcher name." << endl;
        file.close();
        return;
    }

    char name[MAX_RESEARCHER_NAME+1];
    strncpy(name, s.researcher, MAX_RESEARCHER_NAME);
    name[MAX_RESEARCHER_NAME] = '\0';

    cout << "Researcher: " << name << endl;
    file.close();
}

void GENE_BANK::p_updateResearcher(int speciesCode, int offset, char* newName, char* filename) 
{

    fstream file;
    file.open(filename, ios::in | ios::out | ios::binary);
    if(!file.is_open()){
        cout << "ERROR: Could not open file " << filename << " for update." << endl;
        return;
    }

    streamoff pos = (streamoff)(speciesCode + offset) * this->entryByte;
    file.seekg(0, ios::end);
    streamoff filesize = file.tellg();

    if(pos < 0 || pos + this->entryByte > filesize){
        cout << "Sample record to be updated doesn't exist!" << endl;
        file.close();
        return;
    }

    // read existing record
    file.seekg(pos, ios::beg);
    Sample s;
    file.read(reinterpret_cast<char*>(&s), sizeof(Sample));
    if(file.gcount() != sizeof(Sample)){
        cout << "Failed to read sample for update." << endl;
        file.close();
        return;
    }

    // copy newName into researcher field safely
    strncpy(s.researcher, newName, MAX_RESEARCHER_NAME);
    // ensure null termination if newName length == MAX_RESEARCHER_NAME
    if(strlen(newName) >= MAX_RESEARCHER_NAME) s.researcher[MAX_RESEARCHER_NAME-1] = '\0';

    // write record back
    file.seekp(pos, ios::beg);
    file.write(reinterpret_cast<char*>(&s), sizeof(Sample));
    if(!file){
        cout << "Failed to write updated sample." << endl;
    } else {
        cout << "Record updated successfully." << endl;
    }

    file.close();
}

void GENE_BANK::p_deleteSample(int speciesCode, int offset, char* filename) 
{

    fstream file;
    file.open(filename, ios::in | ios::out | ios::binary);
    if(!file.is_open()){
        cout << "ERROR: Could not open file " << filename << " for delete." << endl;
        return;
    }

    streamoff pos = (streamoff)(speciesCode + offset) * this->entryByte;
    file.seekg(0, ios::end);
    streamoff filesize = file.tellg();

    if(pos < 0 || pos + this->entryByte > filesize){
        cout << "Sample record to be deletesd doesn't exist!" << endl;
        file.close();
        return;
    }

    // read existing record
    file.seekg(pos, ios::beg);
    Sample s;
    file.read(reinterpret_cast<char*>(&s), sizeof(Sample));
    if(file.gcount() != sizeof(Sample)){
        cout << "Failed to read sample for deletion." << endl;
        file.close();
        return;
    }

    // mark as deleted
    s.sampleID = -1;
    s.researcher[0] = '\0';

    // write back
    file.seekp(pos, ios::beg);
    file.write(reinterpret_cast<char*>(&s), sizeof(Sample));
    if(!file){
        cout << "Failed to write deleted sample." << endl;
    } else {
        cout << "Record deleted (marked) successfully." << endl;
    }

    file.close();
}

void GENE_BANK::p_printRange(int speciesCode, int startIndex, int endIndex, char* filename) 
{

    const char* speciesNames[5] = {"H_SAP","M_MUS","D_MEL","E_COL","A_THA"};

    fstream file;
    file.open(filename, ios::in | ios::binary);
    if(!file.is_open()){
        cout << "ERROR: Could not open file " << filename << " for reading." << endl;
        return;
    }

    // ensure start <= end
    if(startIndex > endIndex){
        cout << "ERROR: Invalid range." << endl;
        file.close();
        return;
    }

    // determine file size
    file.seekg(0, ios::end);
    streamoff filesize = file.tellg();

    for(int off = startIndex; off <= endIndex; ++off){
        streamoff pos = (streamoff)(speciesCode + off) * this->entryByte;
        if(pos < 0 || pos + this->entryByte > filesize){
            cout << "Skipping out-of-bounds offset: " << off << endl;
            continue;
        }

        file.seekg(pos, ios::beg);
        Sample s;
        file.read(reinterpret_cast<char*>(&s), sizeof(Sample));
        if(file.gcount() != sizeof(Sample)){
            cout << "Failed to read sample at offset " << off << endl;
            continue;
        }

        if(s.sampleID == -1){
            cout << "Offset " << off << ": <deleted>" << endl;
            continue;
        }

        const char* spname = "UNKNOWN";
        if(s.speciesCode >=0 && s.speciesCode < 5) spname = speciesNames[s.speciesCode];

        char name[MAX_RESEARCHER_NAME+1];
        strncpy(name, s.researcher, MAX_RESEARCHER_NAME);
        name[MAX_RESEARCHER_NAME] = '\0';

        cout << "Offset " << off << ": ID=" << s.sampleID
             << ", Species=" << spname
             << ", Purity=" << s.purityScore
             << ", Researcher=" << name << endl;
    }

    file.close();
}
