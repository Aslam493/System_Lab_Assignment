#include<iostream>
#include<string>
#include<cstring>//strtok
#include<vector>
#include<cstdio>//perror
#include<cstdlib>//getenv
#include<unistd.h>//fork() chdir
#include<sys/wait.h>//waitpid(pid,status,value)
#include<fcntl.h> //open
#include<signal.h>// ctrl c
using namespace std;
vector<string> history;
//command & 
void command_ex(vector<char*> &args){
  pid_t pid=fork();
  if(pid==0){
    signal(SIGINT,SIG_DFL);
    execvp(args[0],args.data());
    perror("error");
    exit(1);
  }
  else if(pid>0){
    cout<<"Background_child_process_run"<<pid;
  }
  else{
    perror("fork fail");
  }
  

   
}    
//change of directory
void change_directory(const string &input){
         
        string path;
        if(input.length()==2){ //Only CD go to home and environment variable
            if(getenv("HOME")==NULL){
                    cout<<"Home not set";
            }
            else{
                if(chdir(getenv("HOME"))!=0){
                    perror("cd");
                }
            }
        }
        else{
            if(input[2]==' '){
                path=input.substr(3);
            }
            else{
                path=input.substr(2);
            }
            if(!path.empty()){
               if(chdir(path.c_str())!=0){
                perror("cd");
               }
            }
        }
    }
    vector<string> Quotes(const string &cmd) {
    vector<string> result;
    string cur;
    bool in_single = false;   // inside '   '
    bool in_double = false;   // inside "   "

    for (char c : cmd) {
        if (c == '"' && !in_single) {
           
            in_double = !in_double;
        }
        else if (c == '\'' && !in_double) {
            
            in_single = !in_single;
        }
        else if (!in_single && !in_double && isspace((unsigned char)c)) {
            
            if (!cur.empty()) {
                result.push_back(cur);
                cur.clear();
            }
        }
        else {
           
            cur.push_back(c);
        }
    }

    if (!cur.empty()) {
        result.push_back(cur);
    }

    return result;
}
    //simple parsing
     void execute_without_pipe_redirection(bool background,string &input){
        vector<string> res=Quotes(input);
         if(res.empty()){
            return;
         }

        vector<char*> args;
         for(string &in:res){
            args.push_back(&in[0]);
         }
        /* char token=strtok(&input[0]," ");
            while(token!=NULL){
             args.push_back(token);
            token=strtok(NULL," ");//NULL help in same string }
            }*/
            args.push_back(NULL);//NULL required for execvp function call in child 
        if(background==true){
            command_ex(args);
            return;
        }
        pid_t pid=fork();
        if(pid==0){
            signal(SIGINT,SIG_DFL);
            execvp(args[0],args.data());
            perror("error fault");
            exit(1);
        }
        else if(pid>0){
            //parent
            waitpid(pid,NULL,0);
        }
        else{
            perror("fork not ececute");
        }
   

    }
 void sig_c(int s){
    cout<<"current program terminate \n";
    cout<<"myshell>";
    fflush(stdout);
 }





//redirection parsing
/* void parse_redirection(string &input,vector<char> &args,char* &out,char* &inp,vector<string> &ans){
  char token=strtok(&input[0]," ");
   while(token!=NULL){
    if(strcmp(token,"<")==0){
        token=strtok(NULL," ");
        inp=token;
    }
    else if(strcmp(token,">")==0){
        token=strtok(NULL," ");
        out=token;
    }
    else
      args.push_back(token);
    token=strtok(NULL," ");
    
   }
  out = NULL;
    inp = NULL;
    args.clear();

    vector<string> res = Quotes(input);
    if (res.empty()) return;

    ans.clear();
    ans.reserve(res.size());  
  
       
         
        for(size_t i=0;i<res.size();i++){
            const string &token=res[i];
            if(token=="<"&&i+1<res.size()){
                ans.push_back(res[++i]);
                inp=&ans.back()[0];
                
            }
            else if(token==">"&&i+1<res.size()){
                ans.push_back(res[++i]);
                out=&ans.back()[0];
            }
            else{
                ans.push_back(token);
                args.push_back(&ans.back()[0]);
            }
        }
    
   args.push_back(NULL);
}*/
// Helper: tokenize with special handling for < and >
vector<string> tokenize_redir(const string &cmd) {
    vector<string> result;
    string cur;
    bool in_single = false;
    bool in_double = false;

    for (char c : cmd) {
        if (c == '"' && !in_single) {
            in_double = !in_double;
            continue; // don't keep the quote
        } else if (c == '\'' && !in_double) {
            in_single = !in_single;
            continue; // don't keep the quote
        }

        if (!in_single && !in_double) {
            if (isspace((unsigned char)c)) {
                if (!cur.empty()) {
                    result.push_back(cur);
                    cur.clear();
                }
                continue;
            }

            if (c == '<' || c == '>') {
                if (!cur.empty()) {
                    result.push_back(cur);
                    cur.clear();
                }
                string s(1, c);
                result.push_back(s);
                continue;
            }
        }

        cur.push_back(c);
    }

    if (!cur.empty()) {
        result.push_back(cur);
    }

    return result;
}
void parse_redirection(string &input,
                       vector<char*> &args,
                       char* &out,
                       char* &inp,
                       vector<string> &ans)
{
    
    args.clear();

    vector<string> res = tokenize_redir(input);
    if (res.empty()) return;

    ans.clear();
    ans.reserve(res.size());   

    for (size_t i = 0; i < res.size(); ++i) {
        const string &token = res[i];

        if (token == "<" && i + 1 < res.size()) {
            ans.push_back(res[++i]);          
            inp = const_cast<char*>(ans.back().c_str());             
        }
        else if (token == ">" && i + 1 < res.size()) {
            ans.push_back(res[++i]);
            out = const_cast<char*>(ans.back().c_str()); 
        }
        else {
            ans.push_back(token);            
            args.push_back(const_cast<char*>(ans.back().c_str()) );    
        }
    }

    args.push_back(NULL);
}

// redirection excute command
void excecute_command(char* out,char* inp,vector<char*> &args,bool background){
    pid_t pid=fork();
    if(pid==0){
        signal(SIGINT,SIG_DFL);
        if(inp!=NULL){
          int fd=open(inp,O_RDONLY);
          if(fd<0){
            perror("error");
            exit(1);
          }
           dup2(fd,0);
           close(fd);
        }
        if(out!=NULL){
          int fd=open(out,O_WRONLY|O_CREAT|O_TRUNC,0644);
          if(fd<0){
            perror("error");
            exit(1);
          }
          dup2(fd,1);
          close(fd);
        }
         execvp(args[0],args.data());
         perror("error");
         exit(1);
    
    }
    else if (pid>0){
         if(!background)
        waitpid(pid,NULL,0);
        else{
            cout<<"background child process execute"<< pid;
        }
    }
    else{
        perror("fork Not execute successfully");
    }
   
}
//pipe
void execute_pipe(string input){
    size_t ind=input.find("|");
    string l_com=input.substr(0,ind);
    string r_com=input.substr(ind+1);
    // remove the space from back and front
    while(!l_com.empty()&&l_com.front()==' ')
          l_com.erase(0,1);
    while(!l_com.empty()&&l_com.back()==' ')
           l_com.pop_back();
     while(!r_com.empty()&&r_com.front()==' ')
          r_com.erase(0,1);
    while(!r_com.empty()&&r_com.back()==' ')
           r_com.pop_back();
           if(l_com.empty()||r_com.empty()){
            return;
           }
    vector<char*> args1;
    vector<char*> args2;
    /* char token1=strtok(&l_com[0]," ");
    while(token1!=NULL){
        args1.push_back(token1);
        token1=strtok(NULL," ");
        
    }*/
   vector<string> res=Quotes(l_com);
         if(res.empty()){
            return;
         }

        
         for(string &in:res){
            args1.push_back(&in[0]);
         }
    args1.push_back(NULL);
    /* char* token2=strtok(&r_com[0]," ");
    while(token2!=NULL){
        args2.push_back(token2);
        token2=strtok(NULL," ");
        
    }*/
   vector<string> res1=Quotes(r_com);
         if(res1.empty()){
            return;
         }

       
         for(string &in:res1){
            args2.push_back(&in[0]);
         }
    args2.push_back(NULL);
    int fd[2];
    //fd[0] read end only fd[1] write end only
   
    if(pipe(fd)<0){
        perror("error");
        return;
    }
    pid_t pid1=fork();
    if(pid1==0){
        signal(SIGINT,SIG_DFL);
        dup2(fd[1],1);
        close(fd[0]);
        close(fd[1]);
        execvp(args1[0],args1.data());
        perror("error");
        exit(1);

    }
     pid_t pid2=fork();
    if(pid2==0){
        signal(SIGINT,SIG_DFL);
        dup2(fd[0],0);
        close(fd[1]);
        close(fd[0]);
        execvp(args2[0],args2.data());
        perror("error");
        exit(1);

    }
    //parent close
    close(fd[0]);
    close(fd[1]);
    waitpid(pid1,NULL,0);
    waitpid(pid2,NULL,0);
    
    }
  
  
    
 
// multi stage

      
    void multi_stage_pipe(string input) {
    vector<string> command;
    size_t start = 0;

    // split commands by '|'
    while (true) {
        size_t pos = input.find('|', start);
        if (pos == string::npos) {
            command.push_back(input.substr(start));
            break;
        }
        command.push_back(input.substr(start, pos - start));
        start = pos + 1;
    }

    int n = command.size();
    if (n < 2) return;
    if(n==2){
        execute_pipe(input);
        return;
    }

    // trim spaces around each command
    for (int i = 0; i < n; ++i) {
        while (!command[i].empty() && command[i].front() == ' ')
            command[i].erase(0, 1);
        while (!command[i].empty() && command[i].back() == ' ')
            command[i].pop_back();
    }

    // tokenize each command
    vector<vector<char*>> args(n);
    vector<vector<string>> res(n);
    for (int i = 0; i < n; ++i) {
        res[i]=Quotes(command[i]);
        string &in = command[i];
        for(string &in:res[i]){
            args[i].push_back(&in[0]);
        }
        /* char token = strtok(&in[0], " ");
        while (token != NULL) {
            args[i].push_back(token);
            token = strtok(NULL, " ");
        }*/
        args[i].push_back(NULL);
     }

    // create n-1 pipes
    vector<pair<int,int>> pipes(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        int fd[2];
        if (pipe(fd) < 0) {
            perror("error fault");
            return;
        }
        pipes[i].first  = fd[0];  // read
        pipes[i].second = fd[1];  // write
    }

    // fork n children
    vector<pid_t> pid(n);
    for (int i = 0; i < n; ++i) {
        pid_t pids = fork();
        if (pids == 0) {
            // child i
            signal(SIGINT,SIG_DFL);
            if (i > 0) {
                dup2(pipes[i-1].first, 0);
            }
            if (i < n - 1) {
                dup2(pipes[i].second, 1);
            }
            // close all pipe fds in child
            for (int p = 0; p < n - 1; ++p) {
                close(pipes[p].first);
                close(pipes[p].second);
            }
            execvp(args[i][0], args[i].data());
            perror("error fault");
            exit(1);
        } else if (pids > 0) {
            pid[i] = pids;
        } else {
            perror("fork not excecute successful");
        }
    }

    // parent closes all pipe ends
    for (int k = 0; k < n - 1; ++k) {
        close(pipes[k].first);
        close(pipes[k].second);
    }

    // parent waits all children
    for (int k = 0; k < n; ++k) {
        waitpid(pid[k], NULL, 0);
    }
}

 
    
int main(){
    signal(SIGINT,sig_c);
    string input;
    while(true){
    cout<<"myshell >";
    if(!(getline(cin,input))){ //Ctrl D end of input end of file
        break;
    }
    while(!input.empty()&&input.back()==' '){
         input.pop_back();
    }
    if(input.empty()){   //press enter
        continue;
    }
    if(input=="history"){
        for(int i=0;i<history.size();i++){
            cout<<history[i]<<endl;
        }
        continue;
    }
    history.push_back(input);
    
    if(input=="exit"){
        cout<<"hello";
        break;
    }
    //cd
    if(input.rfind("cd",0)==0){
        change_directory(input);
        continue;
    }
    //parsing
  
  
    bool background=false;
    if(!input.empty()&&input.back()=='&'){
        background=true;
        input.pop_back();
        while(!input.empty()&&input.back()==' '){
            input.pop_back();
        }
    }
     //pipe
     if(input.find('|')!=string::npos){//npos means not found

       //execute_pipe(input);
     multi_stage_pipe(input);
     //continue;
    }
     else if(input.find('<')!=string::npos|| input.find('>')!=string::npos){// redirection check
        vector<char*> args;
         char* inp=NULL;
         char* out=NULL;
         vector<string> ans;
         parse_redirection(input,args,out,inp,ans);
         excecute_command(out,inp,args,background);
         
     }
     else{
        execute_without_pipe_redirection(background,input);
     }
      //zombie 
      while(waitpid(-1,NULL,WNOHANG)>0){
        //cleaned the zombie process
      }
   
    
}
 
}