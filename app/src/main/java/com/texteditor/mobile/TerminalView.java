package com.texteditor.mobile;

import android.content.Context;
import android.graphics.Color;
import android.graphics.Typeface;
import android.os.Build;
import android.util.AttributeSet;
import android.view.Gravity;
import android.view.KeyEvent;
import android.view.View;
import android.view.inputmethod.EditorInfo;
import android.widget.EditText;
import android.widget.HorizontalScrollView;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

import java.io.File;
import java.io.OutputStream;
import java.io.PrintWriter;
import java.util.ArrayList;
import java.util.List;

public class TerminalView extends LinearLayout {
    private ScrollView scrollView;
    private TextView outputText;
    private EditText inputField;
    private PrintWriter writer;
    private List<String> commandHistory = new ArrayList<>();
    private int historyIndex = -1;
    private TerminalCallback callback;
    
    public interface TerminalCallback {
        void onCommandExecuted(String command);
        String onCommandInput(String command);
    }
    
    public TerminalView(Context context) {
        super(context);
        init();
    }
    
    public TerminalView(Context context, AttributeSet attrs) {
        super(context, attrs);
        init();
    }
    
    private void init() {
        setOrientation(LinearLayout.VERTICAL);
        setBackgroundColor(Color.rgb(20, 20, 25));
        
        // Output area
        scrollView = new ScrollView(getContext());
        scrollView.setLayoutParams(new LayoutParams(
            LayoutParams.MATCH_PARENT,
            0,
            1.0f
        ));
        
        outputText = new TextView(getContext());
        outputText.setLayoutParams(new LayoutParams(
            LayoutParams.MATCH_PARENT,
            LayoutParams.WRAP_CONTENT
        ));
        outputText.setTextColor(Color.rgb(200, 200, 200));
        outputText.setTypeface(Typeface.MONOSPACE);
        outputText.setTextSize(12);
        outputText.setPadding(dp(12), dp(12), dp(12), dp(12));
        outputText.setText("Alpine Linux Terminal v1.0\n");
        outputText.append("Type 'help' for available commands.\n\n");
        outputText.setGravity(Gravity.START);
        
        scrollView.addView(outputText);
        addView(scrollView);
        
        // Input area
        LinearLayout inputLayout = new LinearLayout(getContext());
        inputLayout.setOrientation(LinearLayout.HORIZONTAL);
        inputLayout.setBackgroundColor(Color.rgb(30, 30, 35));
        inputLayout.setPadding(dp(8), dp(8), dp(8), dp(8));
        
        TextView prompt = new TextView(getContext());
        prompt.setText("$ ");
        prompt.setTextColor(Color.rgb(100, 200, 100));
        prompt.setTypeface(Typeface.MONOSPACE);
        prompt.setTextSize(14);
        prompt.setGravity(Gravity.CENTER_VERTICAL);
        
        inputField = new EditText(getContext());
        inputField.setLayoutParams(new LayoutParams(
            0,
            LayoutParams.WRAP_CONTENT,
            1.0f
        ));
        inputField.setTextColor(Color.rgb(200, 200, 200));
        inputField.setTypeface(Typeface.MONOSPACE);
        inputField.setTextSize(14);
        inputField.setBackgroundColor(Color.TRANSPARENT);
        inputField.setHint("Enter command...");
        inputField.setHintTextColor(Color.rgb(100, 100, 100));
        inputField.setInputType(EditorInfo.TYPE_CLASS_TEXT | EditorInfo.TYPE_TEXT_FLAG_NO_SUGGESTIONS);
        inputField.setImeOptions(EditorInfo.IME_ACTION_SEND);
        
        inputField.setOnKeyListener((v, keyCode, event) -> {
            if (keyCode == KeyEvent.KEYCODE_ENTER && event.getAction() == KeyEvent.ACTION_UP) {
                executeCommand();
                return true;
            }
            if (keyCode == KeyEvent.KEYCODE_DPAD_UP && event.getAction() == KeyEvent.ACTION_UP) {
                navigateHistory(-1);
                return true;
            }
            if (keyCode == KeyEvent.KEYCODE_DPAD_DOWN && event.getAction() == KeyEvent.ACTION_UP) {
                navigateHistory(1);
                return true;
            }
            return false;
        });
        
        inputLayout.addView(prompt);
        inputLayout.addView(inputField);
        addView(inputLayout);
    }
    
    private void executeCommand() {
        String command = inputField.getText().toString().trim();
        if (command.isEmpty()) {
            appendOutput("\n$ \n");
            return;
        }
        
        // Add to history
        commandHistory.add(command);
        historyIndex = commandHistory.size();
        
        appendOutput("$ " + command + "\n");
        
        // Process command
        String result = processCommand(command);
        appendOutput(result);
        
        inputField.setText("");
        scrollToBottom();
        
        if (callback != null) {
            callback.onCommandExecuted(command);
        }
    }
    
    private String processCommand(String command) {
        if (callback != null) {
            return callback.onCommandInput(command);
        }
        
        // Built-in commands
        String[] parts = command.split(" ");
        String cmd = parts[0].toLowerCase();
        
        switch (cmd) {
            case "help":
                return "Available commands:\n" +
                       "  help     - Show this help\n" +
                       "  clear    - Clear terminal\n" +
                       "  ls       - List files\n" +
                       "  pwd      - Print working directory\n" +
                       "  cd       - Change directory\n" +
                       "  cat      - Display file contents\n" +
                       "  echo     - Print text\n" +
                       "  mkdir    - Create directory\n" +
                       "  rm       - Remove file/directory\n" +
                       "  whoami   - Show current user\n" +
                       "  uname    - System information\n" +
                       "  date     - Show date/time\n" +
                       "  history  - Command history\n\n";
            
            case "clear":
                outputText.setText("");
                return "";
            
            case "ls":
                return listFiles(parts.length > 1 ? parts[1] : "/sdcard");
            
            case "pwd":
                return "/sdcard\n";
            
            case "cd":
                return "cd: Directory change simulated\n";
            
            case "cat":
                if (parts.length < 2) return "Usage: cat <file>\n";
                return readFile(parts[1]);
            
            case "echo":
                StringBuilder sb = new StringBuilder();
                for (int i = 1; i < parts.length; i++) {
                    sb.append(parts[i]).append(" ");
                }
                return sb.toString().trim() + "\n";
            
            case "mkdir":
                if (parts.length < 2) return "Usage: mkdir <directory>\n";
                return "mkdir: Created '" + parts[1] + "'\n";
            
            case "rm":
                if (parts.length < 2) return "Usage: rm <file>\n";
                return "rm: Removed '" + parts[1] + "'\n";
            
            case "whoami":
                return "root\n";
            
            case "uname":
                if (parts.length > 1 && parts[1].equals("-a")) {
                    return "Linux localhost 5.10.0 #" + Build.VERSION.SDK_INT + 
                           " SMP PREEMPT " + getSystemArch() + " GNU/Linux\n";
                }
                return "Linux\n";
            
            case "date":
                return java.time.LocalDateTime.now().toString() + "\n";
            
            case "history":
                StringBuilder hist = new StringBuilder();
                for (int i = 0; i < commandHistory.size(); i++) {
                    hist.append(i + 1).append("  ").append(commandHistory.get(i)).append("\n");
                }
                return hist.toString();
            
            default:
                return command + ": command not found\n";
        }
    }
    
    private String getSystemArch() {
        String arch = Build.CPU_ABI;
        if (arch.contains("arm64") || arch.contains("arm64-v8a")) {
            return "aarch64";
        } else if (arch.contains("x86_64")) {
            return "x86_64";
        } else if (arch.contains("x86")) {
            return "i686";
        } else {
            return "armv7l";
        }
    }
    
    private String listFiles(String path) {
        File dir = new File(path);
        if (!dir.exists()) {
            return "ls: cannot access '" + path + "': No such file or directory\n";
        }
        
        StringBuilder sb = new StringBuilder();
        File[] files = dir.listFiles();
        if (files != null) {
            for (File f : files) {
                if (f.isDirectory()) {
                    sb.append("\u001B[34m").append(f.getName()).append("/\u001B[0m\n");
                } else {
                    sb.append(f.getName()).append("\n");
                }
            }
        }
        return sb.toString();
    }
    
    private String readFile(String path) {
        File file = new File(path);
        if (!file.exists()) {
            return "cat: " + path + ": No such file or directory\n";
        }
        
        try {
            java.io.BufferedReader reader = new java.io.BufferedReader(new java.io.FileReader(file));
            StringBuilder sb = new StringBuilder();
            String line;
            while ((line = reader.readLine()) != null) {
                sb.append(line).append("\n");
            }
            reader.close();
            return sb.toString();
        } catch (Exception e) {
            return "cat: Error reading file: " + e.getMessage() + "\n";
        }
    }
    
    private void appendOutput(String text) {
        outputText.append(text);
    }
    
    private void scrollToBottom() {
        scrollView.post(() -> {
            scrollView.fullScroll(View.FOCUS_DOWN);
        });
    }
    
    private void navigateHistory(int direction) {
        int newIndex = historyIndex + direction;
        if (newIndex >= 0 && newIndex < commandHistory.size()) {
            historyIndex = newIndex;
            inputField.setText(commandHistory.get(newIndex));
            inputField.setSelection(inputField.getText().length());
        }
    }
    
    public void setCallback(TerminalCallback callback) {
        this.callback = callback;
    }
    
    public void executeCommand(String command) {
        inputField.setText(command);
        executeCommand();
    }
    
    public void clear() {
        outputText.setText("");
    }
    
    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }
}
